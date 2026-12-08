//カメラの方を向いた板に、プレイヤーが歩いたときに足もとから立つ小さなほこりを1つ描く
//いくつかの丸いもやもやを重ねて、上から光が当たったように少しだけ立体に見せ、ふくらみながらふちから欠けて消える
//params[0].xはほこりの濃さ
//params[0].yはほこりごとに形をずらす値
//params[0].zは出てから消えるまでの進み具合で、0で出た所、1で消える

static const int kPuffCount = 5; //重ねるもやもやの数
static const float kLumpScale = 3.0f; //もやもやのふちのでこぼこの細かさ
static const float kLumpDepth = 0.22f; //もやもやのふちのでこぼこの深さ
static const float kSwirlSpeed = 0.8f; //もやもやがうねる速さ
static const float kSoftEdge = 0.25f; //もやもやのふちのぼかし
static const float kBoardEdge = 0.2f; //板のふちで四角く切れないように、板のふちからうすくする幅
static const float kFadeIn = 0.08f; //出てから濃くなりきるまでの割合
static const float kEatStart = 0.25f; //ふちから欠け始める進み具合
static const float3 kLightDirection = float3(-0.35f, 0.8f, 0.5f); //もやもやに当たる光の向き
static const float3 kDustLight = float3(1.0f, 0.97f, 0.94f); //光が当たる明るいクリーム色
static const float3 kDustShade = float3(0.88f, 0.8f, 0.84f); //かげのうすいピンクがかった灰色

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
float FootDustHash(float2 p)
{
    return frac(sin(dot(p, float2(127.1f, 311.7f))) * 43758.5453f);
}

//なめらかにつながる乱数
float FootDustNoise(float2 p)
{
    float2 i = floor(p);
    float2 f = frac(p);
    float2 u = f * f * (3.0f - 2.0f * f);
    float a = FootDustHash(i);
    float b = FootDustHash(i + float2(1.0f, 0.0f));
    float c = FootDustHash(i + float2(0.0f, 1.0f));
    float d = FootDustHash(i + float2(1.0f, 1.0f));
    return lerp(lerp(a, b, u.x), lerp(c, d, u.x), u.y);
}

void Surface(SurfaceInput input, inout SurfaceOutput output)
{
    float strength = saturate(input.params[0].x);
    float seed = input.params[0].y;
    float life = saturate(input.params[0].z);
#ifdef MODEL_STAGE_PS
    clip(input.uv.x + 5.0f);
#endif

    //ふちのでこぼこ
    float2 centered = input.uv * 2.0f - 1.0f;
    float swirl = input.time * kSwirlSpeed + seed * 5.0f;
    float lumps = FootDustNoise(centered * kLumpScale + float2(seed * 3.1f, swirl)) * 0.6f
        + FootDustNoise(centered * kLumpScale * 2.3f - float2(swirl, seed)) * 0.4f;

    //出たあとほど広がって、欠けて消えていく
    float spread = 0.6f + 0.4f * life;
    float eat = smoothstep(kEatStart, 1.0f, life) * 0.9f;

    //丸いもやもやを重ねて、いちばん濃い所のふくらみの向きから光の当たり方を決める。下のほうに寄せて、床からわき立つ形にする
    float density = 0.0f;
    float3 normal = float3(0.0f, 0.0f, 1.0f);
    [unroll]
    for (int i = 0; i < kPuffCount; ++i)
    {
        float index = float(i);
        float2 key = float2(index * 1.7f + seed, seed * 0.37f + index);
        float2 center;
        center.x = (FootDustHash(key) - 0.5f) * 1.0f * spread;
        center.y = (FootDustHash(key + 3.1f) - 0.7f) * 0.6f * spread;
        float radius = lerp(0.3f, 0.42f, FootDustHash(key + 7.3f)) * spread;
        float2 offset = (centered - center) / radius;
        float inside = 1.0f - dot(offset, offset);
        if (inside > density)
        {
            density = inside;
            normal = normalize(float3(offset, sqrt(saturate(inside)) + 0.2f));
        }
    }

    //でこぼこで削ってふちを作り、時間がたつほど削る量を増やして欠けさせる
    float shape = density + (lumps - 0.5f) * kLumpDepth * 2.0f - eat;
    float body = smoothstep(0.0f, kSoftEdge, shape);
    float2 edge = 1.0f - abs(centered);
    body *= smoothstep(0.0f, kBoardEdge, min(edge.x, edge.y));
    float fade = smoothstep(0.0f, kFadeIn, life);
    float alpha = saturate(body * fade * strength);
#ifdef MODEL_STAGE_PS
    clip(alpha - 0.01f);
#endif

    //光の当たる上が明るいクリーム色で、下がうすいかげ
    float light = saturate(dot(normal, normalize(kLightDirection)) * 0.7f + 0.35f + (lumps - 0.5f) * 0.2f);
    output.color = lerp(kDustShade, kDustLight, light);
    output.alpha = alpha;
    output.enableLighting = false;
    output.emissive = output.color * 0.25f;
}
