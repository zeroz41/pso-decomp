#ifndef GINJA_GINJATYPEDEFS_H
#define GINJA_GINJATYPEDEFS_H

// The typedef names of the Ninja and Ginja structs, each declared once (C89 allows a typedef only once): headers
// that use a struct before or without its definition include this instead of repeating the typedef.
typedef struct Angle3 Angle3;
typedef struct ChunkCachedVertex ChunkCachedVertex;
typedef struct CollisionSphere CollisionSphere;
typedef struct GinjaModel GinjaModel;
typedef struct GinjaParameter GinjaParameter;
typedef struct GinjaTextureHeader GinjaTextureHeader;
typedef struct GinjaTextureState GinjaTextureState;
typedef struct GinjaVertexArray GinjaVertexArray;
typedef struct GvrTextureDesc GvrTextureDesc;
typedef struct NJS_ARGB NJS_ARGB;
typedef struct NJS_BGRA NJS_BGRA;
typedef struct NJS_CAMERA NJS_CAMERA;
typedef struct NJS_CNK_MODEL NJS_CNK_MODEL;
typedef struct NJS_MDATA2 NJS_MDATA2;
typedef struct NJS_MKEY_A NJS_MKEY_A;
typedef struct NJS_MKEY_A1 NJS_MKEY_A1;
typedef struct NJS_MKEY_F NJS_MKEY_F;
typedef struct NJS_MKEY_P NJS_MKEY_P;
typedef struct NJS_MKEY_QUAT NJS_MKEY_QUAT;
typedef struct NJS_MKEY_SA NJS_MKEY_SA;
typedef struct NJS_MOTION NJS_MOTION;
typedef struct NJS_MOTION_LINK NJS_MOTION_LINK;
typedef struct NJS_OBJECT NJS_OBJECT;
typedef struct NJS_POINT2 NJS_POINT2;
typedef struct NJS_POINT2COL NJS_POINT2COL;
typedef struct NJS_POINT3COL NJS_POINT3COL;
typedef struct NJS_SPRITE NJS_SPRITE;
typedef struct NJS_TEX NJS_TEX;
typedef struct NJS_TEXANIM NJS_TEXANIM;
typedef struct NJS_TEXLIST NJS_TEXLIST;
typedef struct NJS_TEXNAME NJS_TEXNAME;
typedef struct SinCosPair SinCosPair;

#endif
