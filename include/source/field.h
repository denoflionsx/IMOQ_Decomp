#ifndef FIELD_H
#define FIELD_H

#include "libvu0.h"
#include "source/constants.h"

class ccClump;
class ccDistantLight;
class ccModel;
class ccStream;

class tagQUAD {
public:
    /* 0x00 */ sceVu0FVECTOR pos[4];
    /* 0x40 */ sceVu0FVECTOR face[2];
}; /* size 0x60 */
static_assert(sizeof(tagQUAD) == 0x60);

class FIELD {
public:
    /* 0x00 */ tagQUAD quad[imoq::kMapQuadGrid][imoq::kMapQuadGrid];
    /* 0x96000 */ sceVu0FVECTOR vn[imoq::kMapQuadGrid][imoq::kMapQuadGrid];
    /* 0xAF000 */ int flagx;
    /* 0xAF004 */ int flagy;
    /* 0xAF008 */ int chg;
    /* 0xAF00C */ int mx;
    /* 0xAF010 */ int my;
    /* 0xAF014 */ int cx;
    /* 0xAF018 */ int cy;
    /* 0xAF01C */ float minx;
    /* 0xAF020 */ float miny;
    /* 0xAF024 */ float maxx;
    /* 0xAF028 */ float maxy;
    /* 0xAF02C */ float map[imoq::kMapQuadGrid][imoq::kMapQuadGrid];
    /* 0xB5430 */ sceVu0FVECTOR color[imoq::kMapQuadGrid][imoq::kMapQuadGrid];
    /* 0xCE430 */ char check[imoq::kFieldChipGrid][imoq::kFieldChipGrid];
    /* 0xCEA70 */ char check2[imoq::kFieldChipGrid][imoq::kFieldChipGrid];
    /* 0xCF0B0 */ char check3[imoq::kFieldChipGrid][imoq::kFieldChipGrid];
    /* 0xCF6F0 */ char mnt[imoq::kFieldChipGrid][imoq::kFieldChipGrid];
    /* 0xCFD30 */ ccStream* ccsc;

    FIELD();
    ~FIELD();
    void SetCCS(ccStream* p);
    float GetHeight(int x, int y);
    void SetHeight(int x, int y, float z);
    void MakeField(int type);
    void SetSmallMESH(int x, int y, ccModel* model);
    void SetObjectPosition2(unsigned int x, unsigned int y, int w, int h, ccClump* clump, int flatflag, float z);
    int CheckArea(int x, int y, int x2, int y2);
    int CheckAreaHeight(int x, int y, int w, int h);
    int CheckMount(int x, int y, int x2, int y2);
    void Flat(int x, int y, int w, int h);
    void Hide(int x, int y, int w, int h);
    void CalcWorldMeshPosition(float* pos, int x, int y);
    void GetColor(float* n, int x, int y);
    void CalcQuadVertexNormal();
    void CalcVertexColor(float* ambient, ccDistantLight* light);
    void InitQuad();
}; /* size 0xcfd40 */
static_assert(sizeof(FIELD) == 0xcfd40);

void Lambert(float* light, float* n, float* color, float* ambient, float* lightcolor);

#endif
