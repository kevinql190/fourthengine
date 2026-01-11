#include "Exercise6.hlsli"

Texture2D diffuseTex : register(t0);
SamplerState diffuseSampler : register(s0);

float4 main(float3 worldPos : POSITION, float3 normal : NORMAL, float2 coords : TEXCOORD) : SV_TARGET
{
    // Color ambient * Color diffuse + Kd * Color diffuse * Color light * (-N · L) + Ks * Color light * (R · V)^shininess
    // If (-N * L) < 0, then
    // Color ambient * Color diffuse
        
    float3 Dc = hasDiffuseTex ? diffuseTex.Sample(diffuseSampler, coords).rgb * diffuseColor.rgb : diffuseColor.rgb;
    float3 N = normalize(normal);
    float3 R = reflect(L, N);
    float3 V = normalize(viewPos - worldPos);
    float3 dotVR = saturate(dot(V, R));
    float dotNL = saturate(-dot(L, N));
    
    float3 color = Ac * Dc + Kd * Dc * Lc * dotNL + Ks * Lc * pow(dotVR, shininess);
    
    return float4(color, 1.0);
}