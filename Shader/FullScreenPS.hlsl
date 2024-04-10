//------------------------------------------------------------------------------
// Copyright © 2023 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
Texture2D Texture;
SamplerState TextureSampler { Filter = MIN_MAG_MIP_LINEAR; };

void FullScreenPS(float4 Position : SV_POSITION, float2 TexCoord : TEXCOORD0, out float4 Output : SV_TARGET0)
{
    Output = Texture.SampleLevel(TextureSampler, TexCoord, 0.0);
}
