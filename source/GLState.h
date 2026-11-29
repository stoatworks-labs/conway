#pragma once

#include <FFGLSDK.h>

namespace conway
{
/**
	Everything of the host's that this plugin touches, put back as it was: the
	fleet's `HostGLState`, saved on the way into InitGL, ProcessOpenGL and
	DeInitGL and restored on every way out (radar's, filament's shape).

	FFGL asks for the context to be handed back as it was handed over, and
	Resolume renders the rest of the composition with whatever it finds. The
	first version here (radar's ScopedGLState, from `resolume-scopes`) guarded
	ProcessOpenGL only and put back a handful of things; `cwtest --state`, on
	a host with its own everything bound, found the rest. InitGL built its quad
	through ffglex, whose scoped bindings reset to 0 rather than restore, and
	bound its two little textures on whatever unit the host had active: the
	host's vertex array, array buffer and the texture on its active unit came
	back 0. Each draw bound GL_FRAMEBUFFER, so the host's READ framebuffer came
	back as its draw one. And with a host's pixel-unpack buffer bound, every
	texture allocation and upload was read from that buffer instead of from
	memory: the state buffers never existed, and every draw failed.

	While the plugin works: unit 0 active, no unpack buffer, unpack alignment
	4, and blend, depth, scissor and cull off. FFGL promises a default state,
	and each of these would silently blend, clip, reject or redirect a pass if
	a host broke the promise.

	Every early return -- a buffer that would not allocate, a shader that did
	not compile -- puts the state back too, because the destructor does.
*/
struct HostGLState
{
	/// The units the passes bind: the composite's three (current, previous,
	/// the clip), and unit 0 for every allocation and upload.
	static constexpr int kUnits = 3;

	GLint viewport[ 4 ]	  = {};
	GLint scissorBox[ 4 ]	= {};
	GLfloat clearColour[ 4 ] = {};
	GLboolean colourMask[ 4 ] = { GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE };
	GLboolean blend = GL_FALSE, depthTest = GL_FALSE, cullFace = GL_FALSE, scissorTest = GL_FALSE;
	GLboolean programPointSize = GL_FALSE;
	GLint blendSrcRGB = GL_ONE, blendDstRGB = GL_ZERO, blendSrcAlpha = GL_ONE, blendDstAlpha = GL_ZERO;
	GLint blendEqRGB = GL_FUNC_ADD, blendEqAlpha = GL_FUNC_ADD;
	GLint program = 0, vertexArray = 0, arrayBuffer = 0, unpackBuffer = 0;
	GLint drawFramebuffer = 0, readFramebuffer = 0;
	GLint unpackAlignment = 4, packAlignment = 4;
	GLint activeTexture   = GL_TEXTURE0;
	GLint textures[ kUnits ] = {};

	HostGLState()
	{
		glGetIntegerv( GL_VIEWPORT, viewport );
		glGetIntegerv( GL_SCISSOR_BOX, scissorBox );
		//The passes clear their buffers with their own colour. A host that
		//clears with its colour after we return would otherwise clear to ours.
		glGetFloatv( GL_COLOR_CLEAR_VALUE, clearColour );
		//The count pass turns colour writes off; a host that found them off
		//would draw nothing after us.
		glGetBooleanv( GL_COLOR_WRITEMASK, colourMask );
		blend			= glIsEnabled( GL_BLEND );
		depthTest		= glIsEnabled( GL_DEPTH_TEST );
		cullFace		 = glIsEnabled( GL_CULL_FACE );
		scissorTest	  = glIsEnabled( GL_SCISSOR_TEST );
		programPointSize = glIsEnabled( GL_PROGRAM_POINT_SIZE );
		glGetIntegerv( GL_BLEND_SRC_RGB, &blendSrcRGB );
		glGetIntegerv( GL_BLEND_DST_RGB, &blendDstRGB );
		glGetIntegerv( GL_BLEND_SRC_ALPHA, &blendSrcAlpha );
		glGetIntegerv( GL_BLEND_DST_ALPHA, &blendDstAlpha );
		glGetIntegerv( GL_BLEND_EQUATION_RGB, &blendEqRGB );
		glGetIntegerv( GL_BLEND_EQUATION_ALPHA, &blendEqAlpha );
		glGetIntegerv( GL_CURRENT_PROGRAM, &program );
		glGetIntegerv( GL_VERTEX_ARRAY_BINDING, &vertexArray );
		glGetIntegerv( GL_ARRAY_BUFFER_BINDING, &arrayBuffer );
		glGetIntegerv( GL_PIXEL_UNPACK_BUFFER_BINDING, &unpackBuffer );
		glGetIntegerv( GL_DRAW_FRAMEBUFFER_BINDING, &drawFramebuffer );
		glGetIntegerv( GL_READ_FRAMEBUFFER_BINDING, &readFramebuffer );
		glGetIntegerv( GL_UNPACK_ALIGNMENT, &unpackAlignment );
		glGetIntegerv( GL_PACK_ALIGNMENT, &packAlignment );
		glGetIntegerv( GL_ACTIVE_TEXTURE, &activeTexture );
		for( int unit = 0; unit < kUnits; ++unit )
		{
			glActiveTexture( static_cast< GLenum >( GL_TEXTURE0 + unit ) );
			glGetIntegerv( GL_TEXTURE_BINDING_2D, &textures[ unit ] );
		}
		glActiveTexture( GL_TEXTURE0 );

		glDisable( GL_BLEND );
		glDisable( GL_DEPTH_TEST );
		glDisable( GL_CULL_FACE );
		glDisable( GL_SCISSOR_TEST );
		//A buffer allocated on a grid change is glTexImage2D from a null
		//pointer, and a stamp is an upload from memory: with a host's unpack
		//buffer bound, both would be offsets into it.
		glBindBuffer( GL_PIXEL_UNPACK_BUFFER, 0 );
		glPixelStorei( GL_UNPACK_ALIGNMENT, 4 );
	}

	~HostGLState()
	{
		for( int unit = kUnits - 1; unit >= 0; --unit )
		{
			glActiveTexture( static_cast< GLenum >( GL_TEXTURE0 + unit ) );
			glBindTexture( GL_TEXTURE_2D, static_cast< GLuint >( textures[ unit ] ) );
		}
		glActiveTexture( static_cast< GLenum >( activeTexture ) );
		glUseProgram( static_cast< GLuint >( program ) );
		glBindVertexArray( static_cast< GLuint >( vertexArray ) );
		glBindBuffer( GL_ARRAY_BUFFER, static_cast< GLuint >( arrayBuffer ) );
		glBindBuffer( GL_PIXEL_UNPACK_BUFFER, static_cast< GLuint >( unpackBuffer ) );
		glBindFramebuffer( GL_DRAW_FRAMEBUFFER, static_cast< GLuint >( drawFramebuffer ) );
		glBindFramebuffer( GL_READ_FRAMEBUFFER, static_cast< GLuint >( readFramebuffer ) );
		glPixelStorei( GL_UNPACK_ALIGNMENT, unpackAlignment );
		glPixelStorei( GL_PACK_ALIGNMENT, packAlignment );
		glViewport( viewport[ 0 ], viewport[ 1 ], viewport[ 2 ], viewport[ 3 ] );
		glScissor( scissorBox[ 0 ], scissorBox[ 1 ], scissorBox[ 2 ], scissorBox[ 3 ] );
		glClearColor( clearColour[ 0 ], clearColour[ 1 ], clearColour[ 2 ], clearColour[ 3 ] );
		glColorMask( colourMask[ 0 ], colourMask[ 1 ], colourMask[ 2 ], colourMask[ 3 ] );
		glBlendFuncSeparate( static_cast< GLenum >( blendSrcRGB ), static_cast< GLenum >( blendDstRGB ),
							 static_cast< GLenum >( blendSrcAlpha ), static_cast< GLenum >( blendDstAlpha ) );
		glBlendEquationSeparate( static_cast< GLenum >( blendEqRGB ), static_cast< GLenum >( blendEqAlpha ) );
		set( GL_BLEND, blend );
		set( GL_DEPTH_TEST, depthTest );
		set( GL_CULL_FACE, cullFace );
		set( GL_SCISSOR_TEST, scissorTest );
		set( GL_PROGRAM_POINT_SIZE, programPointSize );
	}

	HostGLState( const HostGLState& )			= delete;
	HostGLState& operator=( const HostGLState& ) = delete;

private:
	static void set( GLenum cap, GLboolean on )
	{
		if( on )
			glEnable( cap );
		else
			glDisable( cap );
	}
};

/// Unbind texture units 1 .. count-1 by hand, leaving unit 0 active.
///
/// Call it after the draw, inside the scope of a pass that binds THREE or
/// more units. Every `ffglex::Scoped2DTextureBinding` clears to 0 on exit on
/// whichever unit is active THEN, and every `ScopedSamplerActivation` sets
/// unit 0 on exit -- so unwinding three interleaved pairs clears unit 2, sets
/// unit 0, and then "clears unit 1" on unit 0. Unit 1 stays bound into the
/// host's context, and after DeInitGL it is a deleted texture. Two pairs
/// happen to unwind correctly, which is why the pattern looked safe.
inline void releaseTextureUnits( int count )
{
	for( int unit = count - 1; unit >= 1; --unit )
	{
		glActiveTexture( static_cast< GLenum >( GL_TEXTURE0 + unit ) );
		glBindTexture( GL_TEXTURE_2D, 0 );
	}
	glActiveTexture( GL_TEXTURE0 );
}

/// Unbind texture units 0 .. count-1 and leave unit 0 active. For a pass
/// that binds its units by hand -- the march and the composite bind up to
/// eight, far past what the scoped bindings can unwind (see above).
inline void unbindTextureUnits( int count )
{
	for( int unit = count - 1; unit >= 0; --unit )
	{
		glActiveTexture( static_cast< GLenum >( GL_TEXTURE0 + unit ) );
		glBindTexture( GL_TEXTURE_2D, 0 );
	}
}

/// Bind `texture` to `unit` by hand.
inline void bindUnit( int unit, GLuint texture )
{
	glActiveTexture( static_cast< GLenum >( GL_TEXTURE0 + unit ) );
	glBindTexture( GL_TEXTURE_2D, texture );
}

/// Additive. The sheet's segments are splatted with this: emission adds.
inline void setAdditiveBlend()
{
	glEnable( GL_BLEND );
	glBlendFunc( GL_ONE, GL_ONE );
}

/// Premultiplied "over", for putting a finished image onto the output.
inline void setOverBlend()
{
	glEnable( GL_BLEND );
	glBlendFunc( GL_ONE, GL_ONE_MINUS_SRC_ALPHA );
}

} // namespace conway
