//カメラの方を向いた箱の前と後ろの面に、ごうごう燃えさかる炎のハートの大爆発を描く
//まん中は白く光り、黄色、オレンジ、ふちは赤い炎が外へ立ちのぼり、まわりに光の筋と火の粉が飛ぶ
//params[0].xは爆発の進み具合で0がドンの瞬間、1で消えきる
//params[0].yは炎の明るさ
//params[0].zは炎の形をずらす値

static const float kHeartScale = 0.62f; //面に対するハートの大きさ
static const float kFlameScale = 4.0f; //炎のもくもくの細かさ
static const float kFlameSpeed = 2.6f; //炎が立ちのぼる速さ
static const float kFlameReach = 0.22f; //ハートのふちから外へ立ちのぼる炎の長さ
static const float kRayCount = 38.0f; //まわりの光の筋の数
static const float kSparkRings = 9.0f; //火の粉の列の数
static const float3 kWhiteHot = float3(1.0f, 0.98f, 0.88f); //まん中のいちばん熱い白
static const float3 kYellow = float3(1.0f, 0.82f, 0.28f); //白のまわりの黄色
static const float3 kOrange = float3(1.0f, 0.48f, 0.08f); //炎のオレンジ
static const float3 kRed = float3(0.85f, 0.14f, 0.04f); //ふちの赤い炎
static const float3 kEmber = float3(0.55f, 0.08f, 0.06f); //燃えつきるときの赤黒い残り火

//内側がマイナスで先っぽが原点のハートの距離
float BlastHeartDistance(float2 p)
{
    p.x = abs(p.x);
    if (p.y + p.x > 1.0f)
    {
        return length(p - float2(0.25f, 0.75f)) - 0.35355f;
    }
    float2 toTop = p - float2(0.0f, 1.0f);
    float2 toLine = p - 0.5f * max(p.x + p.y, 0.0f);
    return sqrt(min(dot(toTop, toTop), dot(toLine, toLine))) * sign(p.x - p.y);
}

//0から1の乱数
float BlastHash(float2 p)
{
    return frac(sin(dot(p, float2(127.1f, 311.7f))) * 43758.5453f);
}

//なめらかにつながる乱数
float BlastNoise(float2 p)
{
    float2 i = floor(p);
    float2 f = frac(p);
    float2 u = f * f * (3.0f - 2.0f * f);
    float a = BlastHash(i);
    float b = BlastHash(i + float2(1.0f, 0.0f));
    float c = BlastHash(i + float2(0.0f, 1.0f));
    float d = BlastHash(i + float2(1.0f, 1.0f));
    return lerp(lerp(a, b, u.x), lerp(c, d, u.x), u.y);
}

//細かさをかえて重ねたもくもく
float BlastFbm(float2 p)
{
    float sum = 0.0f;
    float amplitude = 0.5f;
    for (int i = 0; i < 5; ++i)
    {
        sum += BlastNoise(p) * amplitude;
        p = p * 2.03f + float2(1.7f, 9.2f);
        amplitude *= 0.5f;
    }
    return sum;
}

//熱さから炎の色で、0がふちの赤、1がまん中の白
float3 FireColor(float heat)
{
    float3 color = lerp(kRed, kOrange, smoothstep(0.0f, 0.35f, heat));
    color = lerp(color, kYellow, smoothstep(0.35f, 0.7f, heat));
    return lerp(color, kWhiteHot, smoothstep(0.7f, 0.95f, heat));
}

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

void Surface(SurfaceInput input, inout SurfaceOutput output)
{
    float progress = saturate(input.params[0].x);
    float intensity = input.params[0].y;
    float seed = input.params[0].z;
#ifdef MODEL_STAGE_PS
    clip(input.uv.x + 5.0f);
#endif

    float2 centered = (input.uv - 0.5f) * 2.0f;
    float time = input.time;

    //炎は上へ流れながらうねる
    float2 flowUv = centered * kFlameScale + float2(seed * 5.0f, -time * kFlameSpeed);
    float flame = BlastFbm(flowUv);
    float flicker = BlastFbm(centered * kFlameScale * 2.2f + float2(time * 1.3f, -time * kFlameSpeed * 1.6f));

    //ハートの形で、ふちを炎でゆらす
    float2 p = centered / kHeartScale * 0.62f + float2(0.0f, 0.55f);
    p.x += (flicker - 0.5f) * 0.12f;
    float distance = BlastHeartDistance(p);

    //ハートの中はふちほど赤く、まん中ほど白い
    float inside = saturate(-distance / 0.55f);
    float burnOut = smoothstep(0.55f, 1.0f, progress);
    float heat = saturate(inside * 1.3f + (flame - 0.5f) * 0.7f + 0.25f) * (1.0f - burnOut * 0.8f);
    float body = 1.0f - smoothstep(-0.02f, 0.02f, distance);

    //ふちから外へ、上ほど長く立ちのぼる炎
    float reach = kFlameReach * (0.6f + 0.8f * saturate(centered.y * 0.5f + 0.6f)) * (1.0f - burnOut);
    float flameOut = saturate(1.0f - distance / max(reach, 0.001f)) * step(0.0f, distance);
    flameOut *= smoothstep(0.35f, 0.75f, flame + flameOut * 0.3f);

    //まん中からまわりへ放つ光の筋と、外へ飛ぶ火の粉
    float angle = atan2(centered.y, centered.x);
    float radius = length(centered);
    float rays = pow(BlastNoise(float2(angle * kRayCount / 6.2831853f, seed + floor(time * 6.0f) * 0.13f)), 3.0f) * smoothstep(1.0f, 0.25f, radius) * step(0.0f, distance);
    rays *= (1.0f - smoothstep(0.0f, 0.6f, progress));
    float2 sparkGrid = float2(angle * 14.0f, (radius - progress * 0.9f - time * 0.25f) * kSparkRings);
    float2 sparkCell = floor(sparkGrid);
    float2 sparkLocal = frac(sparkGrid) - 0.5f;
    float sparkPick = step(0.88f, BlastHash(sparkCell + seed)) * smoothstep(1.0f, 0.5f, radius);
    float sparks = sparkPick * (1.0f - smoothstep(0.05f, 0.2f, length(sparkLocal))) * step(0.0f, distance) * (1.0f - burnOut);

    //ドンの瞬間はまっ白に光ってから炎の色になり、最後は赤黒く燃えつきて消える
    float flash = 1.0f - smoothstep(0.0f, 0.12f, progress);
    float3 color = FireColor(heat);
    color = lerp(color, kEmber, burnOut * 0.6f * (1.0f - inside));
    color = lerp(color, kWhiteHot, flash);
    float3 outColor = FireColor(0.25f + flameOut * 0.4f);
    float3 rayColor = FireColor(0.55f);

    float bodyAlpha = body * (1.0f - smoothstep(0.75f, 1.0f, progress) * smoothstep(0.2f, 0.8f, flame + (1.0f - inside)));
    float alpha = saturate(bodyAlpha + flameOut * 0.95f + rays * 0.85f + sparks);
    alpha *= 1.0f - smoothstep(0.85f, 1.0f, progress);
#ifdef MODEL_STAGE_PS
    clip(alpha - 0.01f);
#endif

    float3 emissive = color * bodyAlpha + outColor * flameOut + rayColor * rays + kYellow * sparks;
    output.color = float3(0.0f, 0.0f, 0.0f);
    output.alpha = alpha;
    output.enableLighting = false;
    output.emissive = emissive / max(alpha, 0.001f) * intensity * (1.0f + flash);
}
