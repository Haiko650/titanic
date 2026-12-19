#!/usr/bin/env bash
# Test both unlit HLSL expressions outside the editor. This is separate
# from shader compilation for Vulkan / ES in the Android cook.
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p BuildData
for material in Surface Ocean; do
  (
    cat <<'HLSL'
#define Texture2DSample(T,S,C) T.Sample(S,C)
#define Texture2DSampleGrad(T,S,C,X,Y) T.SampleGrad(S,C,X,Y)
Texture2D Atlas,Wood,Steel,NoiseTex;
SamplerState AtlasSampler,WoodSampler,SteelSampler,NoiseTexSampler;
float4 main(float2 Tex0:TEXCOORD0,float2 Tex1:TEXCOORD1,float2 Tex2:TEXCOORD2,
 float2 Tex3:TEXCOORD3,float2 Tex4:TEXCOORD4,float3 ToEye:TEXCOORD5,
 float3 FacingNormal:TEXCOORD6,float Dusk:TEXCOORD7,float Clock:TEXCOORD8,float Economy:TEXCOORD9):SV_Target {
HLSL
    cat "Tools/$material.ush"
    echo '}'
  ) > "BuildData/$material.frag.hlsl"
  glslangValidator -D -V -e main -S frag --auto-map-locations --auto-map-bindings -o "BuildData/$material.spv" "BuildData/$material.frag.hlsl"
done
