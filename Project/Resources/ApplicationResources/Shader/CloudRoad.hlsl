//タイトルの雲の道で、見た目は背景の雲と同じにして、こけた所からもくもくの穴が広がって雲が薄れて消える
//params[0].xは空の色になじむ割合
//params[1].xyzは穴のまん中のワールドの位置
//params[1].wは穴の半径で、0なら穴はあかない

static const float3 kCloudTop = float3(1.0f, 1.0f, 1.0f); //光の当たる上の面のまっ白
static const float3 kCloudShadow = float3(0.80f, 0.78f, 0.95f); //下の面にうつる空のうすいラベンダー
static const float3 kCloudRim = float3(1.0f, 0.92f, 0.97f); //カメラから見たふちのほんのりピンク
static const float3 kSkyHaze = float3(0.88f, 0.85f, 0.97f); //奥の雲がなじむ空の色
static const float3 kHoleGlow = float3(1.0f, 0.86f, 0.95f); //穴のふちの薄れかけたピンク
static const float kShadowStart = 0.15f; //上下の向きのうち影が始まる所
static const float kShadowEnd = 0.85f; //上下の向きのうちまっ白になる所
static const float kRimStrength = 0.5f; //ふちを明るくする強さ
static const float kHoleNoise = 1.7f; //穴のふちのもくもくの細かさ
static const float kHoleWobble = 0.35f; //穴のふちをもくもくゆがめる強さで、半径に対する割合
static const float kHoleFeather = 0.6f; //穴のふちの薄れて見える幅

//0から1の乱数
float RoadHash(float2 p)
{
    return frac(sin(dot(p, float2(127.1f, 311.7f))) * 43758.5453f);
}

//なめらかにつながる乱数
float RoadNoise(float2 p)
{
    float2 i = floor(p);
    float2 f = frac(p);
    float2 u = f * f * (3.0f - 2.0f * f);
    return lerp(lerp(RoadHash(i), RoadHash(i + float2(1.0f, 0.0f)), u.x), lerp(RoadHash(i + float2(0.0f, 1.0f)), RoadHash(i + float2(1.0f, 1.0f)), u.x), u.y);
}

//ライトを通さない光だけで色を出して、穴の中はけずる
void Surface(SurfaceInput input, inout SurfaceOutput output)
{
    //上を向いた面ほど白く、下を向いた面ほど空の色の影
    float up = saturate(input.normal.y * 0.5f + 0.5f);
    float3 color = lerp(kCloudShadow, kCloudTop, smoothstep(kShadowStart, kShadowEnd, up));

    //カメラから見てふちに近いほどほんのりピンクに明るくしてふんわりさせる
    float3 toCamera = normalize(gCameraPosition - input.worldPosition);
    float edge = 1.0f - saturate(dot(input.normal, toCamera));
    color = lerp(color, kCloudRim, edge * edge * kRimStrength);
    color = lerp(color, kSkyHaze, saturate(input.params[0].x));

    //穴のまん中からの水平な長さを、もくもくゆがめた半径とくらべる
    float radius = input.params[1].w;
    if (radius > 0.0f)
    {
        float2 offset = input.worldPosition.xz - input.params[1].xz;
        float wobble = (RoadNoise(input.worldPosition.xz * kHoleNoise + input.time * 0.8f) - 0.5f) * 2.0f;
        float hole = radius * (1.0f + wobble * kHoleWobble);
        float distance = length(offset);
#ifdef MODEL_STAGE_PS
        clip(distance - hole);
#endif
        //ふちの近くほど薄れて光っているように見せる
        float fade = 1.0f - saturate((distance - hole) / kHoleFeather);
        color = lerp(color, kHoleGlow, fade * 0.8f);
    }

    output.color = float3(0.0f, 0.0f, 0.0f);
    output.emissive = color;
}
