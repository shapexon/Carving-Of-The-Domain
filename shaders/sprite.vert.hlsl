cbuffer Camera : register(b0, space1) {
    float4x4 viewProj;
}

cbuffer Image : register(b1, space1) {
    float
}

struct Input
{
    float3 position : TEXCOORD0;
    float4 color: TEXCOORD1;
};


struct Output
{
    float4 color    : TEXCOORD0;
    float4 position : SV_Position;
};

Output main(Input input)
{
    Output output;
    output.position = mul(viewProj, float4(input.position, 1.0f));
    output.color = input.color;
    return output;
}