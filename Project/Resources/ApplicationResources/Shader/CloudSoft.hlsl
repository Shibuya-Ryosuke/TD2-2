//背景の雲で、上はまっ白、下は空の色のうすい影がふんわりうつり、奥ほど空の色になじむ
//params[0].xは空の色になじむ割合で、奥の雲ほど大きい

static const float3 kCloudTop = float3(1.0f, 1.0f, 1.0f); //光の当たる上の面のまっ白
static const float3 kCloudShadow = float3(0.80f, 0.78f, 0.95f); //下の面にうつる空のうすいラベンダー
static const float3 kCloudRim = float3(1.0f, 0.92f, 0.97f); //カメラから見たふちのほんのりピンク
static const float3 kSkyHaze = float3(0.88f, 0.85f, 0.97f); //奥の雲がなじむ空の色
static const float kShadowStart = 0.15f; //上下の向きのうち影が始まる所
static const float kShadowEnd = 0.85f; //上下の向きのうちまっ白になる所
static const float kRimStrength = 0.5f; //ふちを明るくする強さ

//ライトを通さない光だけで色を出して、くっきりした影を出さない
void Surface(SurfaceInput input, inout SurfaceOutput output)
{
    //上を向いた面ほど白く、下を向いた面ほど空の色の影
    float up = saturate(input.normal.y * 0.5f + 0.5f);
    float3 color = lerp(kCloudShadow, kCloudTop, smoothstep(kShadowStart, kShadowEnd, up));

    //カメラから見てふちに近いほどほんのりピンクに明るくしてふんわりさせる
    float3 toCamera = normalize(gCameraPosition - input.worldPosition);
    float edge = 1.0f - saturate(dot(input.normal, toCamera));
    color = lerp(color, kCloudRim, edge * edge * kRimStrength);

    //奥の雲ほど空の色になじませる
    color = lerp(color, kSkyHaze, saturate(input.params[0].x));

    output.color = float3(0.0f, 0.0f, 0.0f);
    output.emissive = color;
}
