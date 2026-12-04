//やられたボスのパーツで、ショックで真っ青になる
//params[0].yは真っ青になる割合

static const float3 kPaleColor = float3(0.42f, 0.55f, 1.0f); //真っ青の色
static const float kPaleKeep = 0.45f; //真っ青でも木目の明るさを残す強さ

void Surface(SurfaceInput input, inout SurfaceOutput output)
{
    float pale = saturate(input.params[0].y);

    //真っ青は木目の明るさを残して青へ寄せる
    float bright = dot(output.color, float3(0.299f, 0.587f, 0.114f));
    float3 paleColor = kPaleColor * saturate(0.35f + bright * kPaleKeep * 2.0f);
    output.color = lerp(output.color, paleColor, pale);
}
