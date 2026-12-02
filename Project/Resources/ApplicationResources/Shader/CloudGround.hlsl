//ゲームオーバーの足元の、縦につぶした大きい雲で、ゲームクリアの雲と同じ明るさのまま、上の面に丸いもこもこの影を描く
//つぶして平らになった面はどこも上を向いて影ができないので、上の面に、ワールドの位置で決めた丸いもこもこを並べる

static const float3 kCloudTop = float3(1.0f, 1.0f, 1.0f); //光の当たる上の面のまっ白
static const float3 kCloudShadow = float3(0.80f, 0.78f, 0.95f); //下の面にうつる空のうすいラベンダー
static const float3 kCloudRim = float3(1.0f, 0.92f, 0.97f); //カメラから見たふちのほんのりピンク
static const float kShadowStart = 0.15f; //上下の向きのうち影が始まる所
static const float kShadowEnd = 0.85f; //上下の向きのうちまっ白になる所
static const float kRimStrength = 0.5f; //ふちを明るくする強さ

static const float kTopStart = 0.9f; //上下の向きのうち、もこもこを描き始める所
static const float kTopEnd = 0.98f; //上下の向きのうち、もこもこを描ききる所
static const float kPuffSize = 2.0f; //もこもこ1つが並ぶ間かく
static const float kPuffRadius = 1.2f; //もこもこ1つのふくらみの半径
static const float kPuffJitter = 0.8f; //もこもこの真ん中をばらばらにずらす割合
static const float kPuffBend = 0.3f; //ふくらみの坂を、向きに変える強さ
static const float3 kPuffLight = float3(-0.3f, 0.85f, -0.43f); //もこもこを照らす向きで、左上の手前から
static const float kPuffLitStart = 0.6f; //もこもこの照らされ方のうち影が始まる所
static const float kPuffLitEnd = 0.97f; //もこもこの照らされ方のうちまっ白になる所
static const float kValleyStart = 0.15f; //ふくらみの高さのうち、谷の影が始まる所
static const float kValleyEnd = 0.6f; //ふくらみの高さのうち、谷の影がなくなる所

//升目の番号から、0から1のずらしを2つ作る
float2 Hash2(float2 cell)
{
    float2 p = float2(dot(cell, float2(127.1f, 311.7f)), dot(cell, float2(269.5f, 183.3f)));
    return frac(sin(p) * 43758.5453f);
}

//上の面のxzの位置に、まわりのもこもこのふくらみを足し合わせ、その坂の向きと高さから色を決める
float3 PuffColor(float2 position)
{
    float2 cell = floor(position / kPuffSize);
    float height = 0.0f;
    float2 slope = float2(0.0f, 0.0f);
    [unroll]
    for (int z = -1; z <= 1; ++z)
    {
        [unroll]
        for (int x = -1; x <= 1; ++x)
        {
            float2 neighbor = cell + float2(x, z);
            float2 center = (neighbor + 0.5f + (Hash2(neighbor) - 0.5f) * kPuffJitter) * kPuffSize;
            float2 offset = position - center;
            float bump = exp(-dot(offset, offset) / (kPuffRadius * kPuffRadius));
            height += bump;
            slope += offset * (-2.0f / (kPuffRadius * kPuffRadius)) * bump;
        }
    }

    //坂の向きで左上の手前から照らし、ふくらみの低い谷は影にする
    float3 normal = normalize(float3(-slope.x * kPuffBend, 1.0f, -slope.y * kPuffBend));
    float lit = saturate(dot(normal, normalize(kPuffLight)));
    float bright = smoothstep(kPuffLitStart, kPuffLitEnd, lit) * smoothstep(kValleyStart, kValleyEnd, height);
    return lerp(kCloudShadow, kCloudTop, bright);
}

void Surface(SurfaceInput input, inout SurfaceOutput output)
{
    //横と下の面は、ほかの雲と同じく上を向くほど白く、下ほど空の色の影
    float up = saturate(input.normal.y * 0.5f + 0.5f);
    float3 color = lerp(kCloudShadow, kCloudTop, smoothstep(kShadowStart, kShadowEnd, up));

    //上を向いた面には、もこもこを描く
    float top = smoothstep(kTopStart, kTopEnd, up);
    color = lerp(color, PuffColor(input.worldPosition.xz), top);

    //カメラから見てふちに近いほどほんのりピンクに明るくしてふんわりさせる
    float3 toCamera = normalize(gCameraPosition - input.worldPosition);
    float edge = 1.0f - saturate(dot(input.normal, toCamera));
    color = lerp(color, kCloudRim, edge * edge * kRimStrength);

    output.color = float3(0.0f, 0.0f, 0.0f);
    output.emissive = color;
}
