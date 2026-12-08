//床に寝かせた板に、ボスの攻撃の警告の範囲を描く
//となりに警告のマスがある方には線を引かず、範囲のふちだけに線を引いて、中はうすく光ってゆっくり脈打つ
//床の絵にまぎれないように中を濃くふちの線を太くするが、ブルームはほんの少しだけかかるように発光は弱くする
//場所が決まった警告は、中をもっと濃くして速く脈打つ
//しましまのない範囲には、まん中から外へ広がる波紋を流し、打つ直前ほど速く濃くする
//params[0].xyzwは+x、-x、+z、-zのとなりに警告のマスがあれば1
//params[1].zはしましまを出すなら1で、場所が決まっていれば2を足す
//しましまを出すとき、params[1].xyは突進で進む向き、params[1].wは1マスの大きさ
//しましまを出さないとき、params[1].xyは範囲のまん中のワールドのXZ、params[1].wは打つ直前の近さで、0から1へ上がるほど波紋が速い

static const float kLineWidth = 0.13f; //ふちの線の太さで、マスの半分に対する割合
static const float kLineSoft = 0.04f; //ふちの線のぼかし
static const float kFillAlpha = 0.42f; //中の濃さ
static const float kLineAlpha = 0.95f; //ふちの線の濃さ
static const float kPulseSpeed = 3.0f; //脈打つ速さ
static const float kPulseDepth = 0.35f; //脈打つ深さ
static const float kInnerGlow = 0.35f; //ふちに近いほど中が濃くなる幅
static const float kStripeScale = 1.6f; //1マスに入るしましまの数
static const float kStripeSpeed = 1.8f; //しましまが流れる速さ
static const float kStripeBend = 0.5f; //しましまを進む向きをさす山形に曲げる強さ
static const float kStripeAlpha = 0.3f; //しましまの濃さ
static const float kDarken = 0.9f; //色を少し暗くする割合
static const float kGlow = 0.22f; //弱い発光の強さ
static const float kLockedPulseRate = 2.5f; //場所が決まった警告の脈打つ速さの倍率
static const float kLockedFill = 0.15f; //場所が決まった警告の中に足す濃さ
static const float kRippleScale = 0.45f; //ワールドの1あたりの波紋の数
static const float kRippleSpeed = 0.7f; //ふだんの波紋が1秒に広がる数
static const float kRippleFastSpeed = 2.4f; //打つ直前の波紋が1秒に広がる数
static const float kRippleRise = 0.08f; //波紋の外側のふちの立ち上がりの幅
static const float kRippleTail = 0.35f; //波紋の内側へうすれていく幅
static const float kRippleAlpha = 0.3f; //波紋の濃さ
static const float kRippleFastAlpha = 0.45f; //打つ直前の波紋の濃さ

#define USE_CUSTOM_VERTEX
//板の面の中の位置をUVにする。板はXで90度倒すので、UVのyが床のZのプラスになる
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
#ifdef MODEL_STAGE_PS
    clip(input.uv.x + 5.0f);
#endif
    float4 neighbor = saturate(input.params[0]);
    float2 flow = input.params[1].xy;
    float locked = step(1.5f, input.params[1].z);
    float hasFlow = step(0.5f, input.params[1].z - locked * 2.0f);
    float tile = max(input.params[1].w, 0.01f);
    float urgency = max(saturate(input.params[1].w), locked) * (1.0f - hasFlow);

    //となりに警告のないふちまでの近さ。となりがある方は遠いことにする
    float2 p = input.uv * 2.0f - 1.0f;
    float4 toEdge = float4(1.0f - p.x, 1.0f + p.x, 1.0f - p.y, 1.0f + p.y) + neighbor * 10.0f;
    float edge = min(min(toEdge.x, toEdge.y), min(toEdge.z, toEdge.w));
    float border = 1.0f - smoothstep(kLineWidth, kLineWidth + kLineSoft, edge);

    //中はふちに近いほど少し濃く、ゆっくり脈打つ
    float pulseSpeed = kPulseSpeed * lerp(1.0f, kLockedPulseRate, locked);
    float pulse = 1.0f - kPulseDepth * (0.5f + 0.5f * sin(input.time * pulseSpeed));
    float inner = 1.0f + (1.0f - smoothstep(0.0f, kInnerGlow, edge)) * 0.6f;
    float fill = (kFillAlpha + kLockedFill * locked) * pulse * inner;

    //突進の道は、進む向きをさす山形のしましまを流す。前後はとなりのマスとつながるように場所から決める
    float2 side = float2(-flow.y, flow.x);
    float along = dot(input.worldPosition.xz, flow) / tile + abs(dot(p, side)) * kStripeBend;
    float stripe = smoothstep(0.35f, 0.5f, frac(along * kStripeScale - input.time * kStripeSpeed));
    stripe *= 1.0f - smoothstep(0.65f, 0.8f, frac(along * kStripeScale - input.time * kStripeSpeed));
    fill += stripe * kStripeAlpha * hasFlow;

    //しましまのない範囲は、まん中から外へ広がる波紋を流す。外側のふちがくっきりで、内側へうすれる
    float spread = length(input.worldPosition.xz - flow);
    float rippleSpeed = lerp(kRippleSpeed, kRippleFastSpeed, urgency);
    float ripplePhase = frac(spread * kRippleScale - input.time * rippleSpeed);
    //波紋の山は位相が0の所。0より少し大きい外側はすぐ消え、1より少し小さい内側はゆっくりうすれる
    float ring = (1.0f - smoothstep(0.0f, kRippleRise, ripplePhase)) + smoothstep(1.0f - kRippleTail, 1.0f, ripplePhase);
    fill += ring * lerp(kRippleAlpha, kRippleFastAlpha, urgency) * (1.0f - hasFlow);

    float alpha = saturate(max(fill, border * kLineAlpha));
#ifdef MODEL_STAGE_PS
    clip(alpha - 0.01f);
#endif
    float3 color = output.color * kDarken;
    output.color = color;
    output.alpha = alpha;
    output.enableLighting = false;
    output.emissive = color * kGlow * (0.4f + border);
}
