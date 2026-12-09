struct VertexShaderOutput
{
    float4 Position : SV_POSITION;
    float2 UV : UV_TEXCOORD;
    float3 Normal : NORMAL;
    float3 WorldNormal : WORLDNORMAL;
    float3 WorldPos : WORLDPOS;
    uint vert_Id : ID;
};

cbuffer MaterialData : register(b2)
{
    float3 color;    
};

float4 main(VertexShaderOutput input) : SV_TARGET
{
    return float4(color, 1);
}