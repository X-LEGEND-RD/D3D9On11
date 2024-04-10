//------------------------------------------------------------------------------
// Copyright © 2023 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
static const float4 VertexData[3] =
{
    float4(-1.0, -1.0, 0.0,  1.0),
    float4(-1.0,  3.0, 0.0, -1.0),
    float4( 3.0, -1.0, 2.0,  1.0),
};

void FullScreenVS(uint ID : SV_VERTEXID, out float4 Position : SV_POSITION, out float2 TexCoord : TEXCOORD0)
{
    Position = float4(VertexData[ID].xy, 0.0, 1.0);
    TexCoord = VertexData[ID].zw;
}
