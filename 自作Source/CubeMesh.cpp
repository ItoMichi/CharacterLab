#include "CubeMesh.h"

namespace
{
    constexpr float kU0 = 0.0f;
    constexpr float kU1 = 1.0f / 3.0f;
    constexpr float kU2 = 2.0f / 3.0f;
    constexpr float kU3 = 1.0f;

    constexpr float kV0 = 0.0f;
    constexpr float kV1 = 0.5f;
    constexpr float kV2 = 1.0f;

    //PickerとPainter共通の3列×2行
    const float kVertices[] =
    {
        //前面
        -0.5f, -0.5f,  0.5f,    0.0f,  0.0f,  1.0f,    kU0, kV0,
         0.5f, -0.5f,  0.5f,    0.0f,  0.0f,  1.0f,    kU1, kV0,
         0.5f,  0.5f,  0.5f,    0.0f,  0.0f,  1.0f,    kU1, kV1,
        -0.5f,  0.5f,  0.5f,    0.0f,  0.0f,  1.0f,    kU0, kV1,

        //背面
         0.5f, -0.5f, -0.5f,    0.0f,  0.0f, -1.0f,    kU1, kV0,
        -0.5f, -0.5f, -0.5f,    0.0f,  0.0f, -1.0f,    kU2, kV0,
        -0.5f,  0.5f, -0.5f,    0.0f,  0.0f, -1.0f,    kU2, kV1,
         0.5f,  0.5f, -0.5f,    0.0f,  0.0f, -1.0f,    kU1, kV1,

        //左面
         -0.5f, -0.5f, -0.5f,   -1.0f,  0.0f,  0.0f,    kU2, kV0,
         -0.5f, -0.5f,  0.5f,   -1.0f,  0.0f,  0.0f,    kU3, kV0,
         -0.5f,  0.5f,  0.5f,   -1.0f,  0.0f,  0.0f,    kU3, kV1,
         -0.5f,  0.5f, -0.5f,   -1.0f,  0.0f,  0.0f,    kU2, kV1,

        //右面
          0.5f, -0.5f,  0.5f,    1.0f,  0.0f,  0.0f,    kU0, kV1,
          0.5f, -0.5f, -0.5f,    1.0f,  0.0f,  0.0f,    kU1, kV1,
          0.5f,  0.5f, -0.5f,    1.0f,  0.0f,  0.0f,    kU1, kV2,
          0.5f,  0.5f,  0.5f,    1.0f,  0.0f,  0.0f,    kU0, kV2,

        //上面
          -0.5f,  0.5f,  0.5f,    0.0f,  1.0f,  0.0f,    kU1, kV1,
           0.5f,  0.5f,  0.5f,    0.0f,  1.0f,  0.0f,    kU2, kV1,
           0.5f,  0.5f, -0.5f,    0.0f,  1.0f,  0.0f,    kU2, kV2,
          -0.5f,  0.5f, -0.5f,    0.0f,  1.0f,  0.0f,    kU1, kV2,

        //下面
          -0.5f, -0.5f, -0.5f,    0.0f, -1.0f,  0.0f,    kU2, kV1,
           0.5f, -0.5f, -0.5f,    0.0f, -1.0f,  0.0f,    kU3, kV1,
           0.5f, -0.5f,  0.5f,    0.0f, -1.0f,  0.0f,    kU3, kV2,
          -0.5f, -0.5f,  0.5f,    0.0f, -1.0f,  0.0f,    kU2, kV2
    };

    const unsigned int kIndices[] =
    {
         0,  1,  2,
         2,  3,  0,

         4,  5,  6,
         6,  7,  4,

         8,  9, 10,
        10, 11,  8,

        12, 13, 14,
        14, 15, 12,

        16, 17, 18,
        18, 19, 16,

        20, 21, 22,
        22, 23, 20
    };
}

Mesh CreateCubeMesh()
{
    const GLsizei indexCount = static_cast<GLsizei>(sizeof(kIndices) / sizeof(kIndices[0]));
    return Mesh(kVertices, sizeof(kVertices), kIndices, indexCount);
}
