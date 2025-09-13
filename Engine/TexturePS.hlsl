// t0 레지스터 바인딩: PS에서 사용할 2D Texture Resource
Texture2D Texture : register(t0);
// s0 레지스터 바인딩: 샘플러 객체
SamplerState Sampler : register(s0);
struct PS_INPUT
{
    float4 Position : SV_Position;
    float4 Color : COLOR0;
    float2 TexCoord : TEXCOORD0;
};
float4 main(PS_INPUT input) : SV_TARGET
{
    // Get pixel color from texture using UV 
    float4 textureColor = Texture.Sample(Sampler, input.TexCoord);
    float4 output = input.Color * textureColor;
    return output;
}