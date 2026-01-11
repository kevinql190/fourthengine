cbuffer Material : register(b1)
{
    float4 color;
    bool hasColorTex;
};
Texture2D colorTex : register(t0);
SamplerState colorSampler : register(s0);

float4 main(float2 coords : TEXCOORD) : SV_TARGET
{
    return hasColorTex ? colorTex.Sample(colorSampler, coords) * color : color; // Multiply texture color by material color if texture is present
}