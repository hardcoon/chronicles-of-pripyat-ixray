#pragma once

// refs
struct	FSlideWindowItem;

#include "FBasicVisual.h"

class	FTreeVisual				:	public dxRender_Visual, public IRender_Mesh
{
private:
	struct	_5color
	{
		Fvector					rgb;		// - all static lighting
		float					hemi;		// - hemisphere
		float					sun;		// - sun
	};
protected:
	_5color						c_scale;
	_5color						c_bias;
	Fmatrix						xform;
public:
	virtual void Render			(float LOD		);									// LOD - Level Of Detail  [0.0f - min, 1.0f - max], Ignored
	virtual void Load			(LPCSTR N, IReader *data, u32 dwFlags);
	virtual void Copy			(dxRender_Visual *pFrom	);
	virtual void Release		();

#if RENDER == R_R4
	// COP_ENGINE_PATCH: COP-ENG-335. Only non-virtual helpers, no mesh layout changes.
	void WriteInstance(Fvector4* rows, const Fmatrix& view) const;
#endif
	FTreeVisual(void);
	virtual ~FTreeVisual(void);
};

class FTreeVisual_ST :	public FTreeVisual
{
	typedef FTreeVisual inherited;
public:
					FTreeVisual_ST	(void);
	virtual			~FTreeVisual_ST	(void);

	virtual void	Render			(float LOD		);									// LOD - Level Of Detail  [0.0f - min, 1.0f - max], Ignored
	virtual void	Load			(LPCSTR N, IReader *data, u32 dwFlags);
	virtual void	Copy			(dxRender_Visual *pFrom	);
	virtual void	Release			();
private:
	FTreeVisual_ST				(const FTreeVisual_ST& other);
	void	operator=			( const FTreeVisual_ST& other);
};

class FTreeVisual_PM :	public FTreeVisual
{
	typedef FTreeVisual inherited;
private:
	FSlideWindowItem*	pSWI;
	u32					last_lod;
public:
#if RENDER == R_R4
	// COP_ENGINE_PATCH: COP-ENG-335. A batched PM must update last_lod just like a single draw.
	const FSlideWindow& SelectWindow(float lod);
#endif
					FTreeVisual_PM	(void);
	virtual			~FTreeVisual_PM	(void);

	virtual void	Render			(float LOD		);									// LOD - Level Of Detail  [0.0f - min, 1.0f - max], Ignored
	virtual void	Load			(LPCSTR N, IReader *data, u32 dwFlags);
	virtual void	Copy			(dxRender_Visual *pFrom	);
	virtual void	Release			();
private:
	FTreeVisual_PM				(const FTreeVisual_PM& other);
	void	operator=			( const FTreeVisual_PM& other);
};

const int		FTreeVisual_tile	= 16;
const int		FTreeVisual_quant	= 32768/FTreeVisual_tile;
