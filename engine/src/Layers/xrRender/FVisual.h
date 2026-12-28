// FVisual.h: interface for the FVisual class.
//
//////////////////////////////////////////////////////////////////////
#ifndef FVisualH
#define FVisualH
#pragma once

#ifdef _EDITOR
#	include "fbasicvisual.h"
#else
#	include "fbasicvisual.h"
#endif

// COP_ENGINE_PATCH: COP-ENG-328. Only level-owned visuals receive an alternate index buffer.
class	Fvisual					: public		dxRender_Visual, public IRender_Mesh
{
protected:
	IRender_Mesh* m_filtered = nullptr;
	u32 m_maskBit = 0;
	bool renderMasked();
public:
	#if RENDER==R_R4
    // COP_ENGINE_PATCH: COP-ENG-340. Only level-owned MT_NORMAL receives a slot.
    u32 pfStaticPack = 0;
    bool hasStaticMask() const { return m_maskBit != 0; }
#endif
    static void bindMask(dxRender_Visual* visual, u32 id, u32 type, IReader* chunk);
	IRender_Mesh*				m_fast			;	
public:
	virtual void				Render			(float LOD		);		// LOD - Level Of Detail  [0.0f - min, 1.0f - max], Ignored ?
	virtual void				Load			(LPCSTR N, IReader *data, u32 dwFlags);
	virtual void				Copy			(dxRender_Visual *pFrom	);
	virtual void				Release			();

	Fvisual();
	virtual ~Fvisual();
};

#endif 
