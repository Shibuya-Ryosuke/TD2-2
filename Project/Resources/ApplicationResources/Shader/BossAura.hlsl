//形態が変わるボスの後ろに置いた、カメラの方を向いた板に、ゆらゆら上へ流れるパステルの炎のオーラと、小さなハートとキラキラを描く
//params[0].xはオーラの濃さで、0で見えない

static const float kBodyWidth = 0.42f; //まん中の体の形の横の半径
static const float kBodyHeight = 0.6f; //まん中の体の形の縦の半径
static const float kFlameWidth = 0.32f; //体のまわりに炎が広がる幅
static const float kTongueCount = 7.0f; //まわりに並ぶ炎の舌の数
static const float kTongueSpeed = 3.0f; //炎の舌がゆらゆらする速さ
static const float kRiseSpeed = 1.6f; //もやもやが上へ流れる速さ
static const float kLumpScale = 3.5f; //もやもやの細かさ
static const float kTopStretch = 0.9f; //上ほど炎を長くのばす強さ
static const float3 kPink = float3(1.0f, 0.62f, 0.84f); //炎のふちのピンク
static const float3 kYellow = float3(1.0f, 0.93f, 0.62f); //炎の上のほうのクリームイエロー
static const float3 kCore = float3(1.0f, 0.97f, 1.0f); //体に近い所の白
static const float kSparkGrid = 7.0f; //ハートとキラキラを並べるます目の細かさ
static const float kSparkSpeed = 0.9f; //ハートとキラキラが上へのぼる速さ
static const float kHeartSize = 0.32f; //ます目の中のハートの大きさ
static const float kTwinkleSize = 0.08f; //ます目の中のキラキラの大きさ

#define USE_CUSTOM_VERTEX
//前と後ろの面だけ面の中の位置をUVにして、ほかの面は描かない印をつける
void Vertex(inout VertexInput v, ModelInstance instance)
{
    if (abs(v.normal.z) > 0.5f)
    {
        v.texcoord = v.position.xy * 0.5f + 0.5f;
    }
    else
    {
        v.texcoord = float2(-10.0f, -10.0f);
    }
}

//0から1の乱数
float AuraHash(float2 p)
{
    return frac(sin(dot(p, float2(127.1f, 311.7f))) * 43758.5453f);
}

//なめらかにつながる乱数
float AuraNoise(float2 p)
{
    float2 i = floor(p);
    float2 f = frac(p);
    float2 u = f * f * (3.0f - 2.0f * f);
    float a = AuraHash(i);
    float b = AuraHash(i + float2(1.0f, 0.0f));
    float c = AuraHash(i + float2(0.0f, 1.0f));
    float d = AuraHash(i + float2(1.0f, 1.0f));
    return lerp(lerp(a, b, u.x), lerp(c, d, u.x), u.y);
}

//pの長さの2乗
float LengthSquared(float2 p)
{
    return dot(p, p);
}

//下がとがったハートの形の、ふちまでの近さで、内側がマイナス。pは下のとがりが0で上が1くらい
float HeartShape(float2 p)
{
    p.x = abs(p.x);
    if (p.y + p.x > 1.0f)
    {
        return sqrt(LengthSquared(p - float2(0.25f, 0.75f))) - 0.35355f;
    }
    float toTop = LengthSquared(p - float2(0.0f, 1.0f));
    float toSide = LengthSquared(p - 0.5f * max(p.x + p.y, 0.0f));
    return sqrt(min(toTop, toSide)) * sign(p.x - p.y);
}

void Surface(SurfaceInput input, inout SurfaceOutput output)
{
    float strength = saturate(input.params[0].x);
#ifdef MODEL_STAGE_PS
    clip(input.uv.x + 5.0f);
#endif
    float2 centered = input.uv * 2.0f - 1.0f;
    float time = input.time;

    //体の形の楕円からどれだけ外にいるか。上ほど炎がのびるように縦を縮めて測る
    float stretch = 1.0f + saturate(centered.y) * kTopStretch;
    float2 body = float2(centered.x / kBodyWidth, centered.y / (kBodyHeight * stretch));
    float outside = length(body) - 1.0f;

    //まわりに並ぶ炎の舌がゆらゆら上へ流れ、もやもやでふちが欠ける
    float angle = atan2(centered.x, centered.y);
    float tongue = 0.5f + 0.5f * sin(angle * kTongueCount + time * kTongueSpeed + centered.y * 4.0f);
    float lumps = AuraNoise(centered * kLumpScale + float2(0.0f, -time * kRiseSpeed));
    float reach = kFlameWidth * (0.55f + 0.45f * tongue) * (0.7f + 0.6f * lumps) * stretch;
    float flame = 1.0f - smoothstep(0.0f, reach, outside * kBodyWidth);
    flame *= smoothstep(-0.25f, 0.05f, outside);

    //体に近い所は白、外へ行くほどピンク、上ほどクリームイエロー
    float edge = saturate(outside * kBodyWidth / max(reach, 0.001f));
    float3 color = lerp(kCore, kPink, edge);
    color = lerp(color, kYellow, saturate(centered.y * 0.8f + 0.2f) * edge);

    //ます目ごとにハートかキラキラを1つ置いて、上へのぼらせる
    float2 sparkUv = centered * kSparkGrid + float2(0.0f, -time * kSparkSpeed * kSparkGrid * 0.3f);
    float2 cell = floor(sparkUv);
    float2 local = frac(sparkUv) - 0.5f;
    float pick = AuraHash(cell);
    float2 jitter = (float2(AuraHash(cell + 3.1f), AuraHash(cell + 7.7f)) - 0.5f) * 0.4f;
    local -= jitter;
    float heart = (1.0f - smoothstep(-0.02f, 0.02f, HeartShape(local / kHeartSize + float2(0.0f, 0.5f)) * kHeartSize)) * step(0.82f, pick);
    float twinkle = (1.0f - smoothstep(0.0f, kTwinkleSize, abs(local.x) * abs(local.y) * 40.0f + length(local) * 0.5f)) * step(0.6f, pick) * (1.0f - step(0.82f, pick));
    float sparkArea = smoothstep(0.0f, 0.15f, outside) * (1.0f - smoothstep(0.35f, 0.7f, outside));
    float spark = saturate(heart + twinkle) * sparkArea * (0.6f + 0.4f * sin(time * 8.0f + pick * 30.0f));
    color = lerp(color, float3(1.0f, 0.45f, 0.72f), heart * sparkArea);

    float alpha = saturate((flame * 0.85f + spark) * strength);
#ifdef MODEL_STAGE_PS
    clip(alpha - 0.01f);
#endif
    output.color = color;
    output.alpha = alpha;
    output.enableLighting = false;
    output.emissive = color * 0.35f;
}
