//天球の画像を縦にくり返さず、画面に映る所より上は画像のいちばん上の色、下はいちばん下の色をのばす
//横はくり返して、雲が流れてもつながる

static const float kEdge = 0.004f; //画像のふちのにじみを読まないように、上と下を少し内側で止める

void Surface(SurfaceInput input, inout SurfaceOutput output)
{
    float2 uv = float2(input.uv.x, clamp(input.uv.y, kEdge, 1.0f - kEdge));
    float4 textureColor = SampleMainTexture(uv);
    output.color = input.instance.color.rgb * textureColor.rgb;
}
