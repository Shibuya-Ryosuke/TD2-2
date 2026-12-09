//カメラの方を向いた板に、ウインクのキランとした光の十字を描く
//縦横の長い光と、ななめの短い光と、まん中の丸い光で、ぽんと大きくなってから少し回りながら小さく消える
//params[0].xは進み具合で、0で出始め、1で消えきる

static const float kLongRay = 0.95f; //縦横の光の長さ
static const float kShortRay = 0.45f; //ななめの光の長さ
static const float kRayWidth = 0.05f; //光のつけねの太さ
static const float kCoreRadius = 0.16f; //まん中の丸い光の半径
static const float kPopEnd = 0.3f; //ここまでに大きくなりきる進み具合
static const float kTurn = 0.6f; //消えるまでに回るラジアン
static const float3 kGlintColor = float3(1.0f, 0.97f, 0.88f); //光の色で、ほんのり黄色い白
static const float3 kEdgeColor = float3(1.0f, 0.7f, 0.88f); //光のふちのピンク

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

//spotの所での、向きdirectionにのびて先へ細くなる光の濃さ
float GlintRay(float2 spot, float2 direction, float rayLength)
{
    float along = dot(spot, direction);
    float across = abs(spot.x * direction.y - spot.y * direction.x);
    float taper = saturate(1.0f - abs(along) / rayLength);
    return smoothstep(max(kRayWidth * taper, 0.0001f), 0.0f, across) * taper;
}

void Surface(SurfaceInput input, inout SurfaceOutput output)
{
    float progress = saturate(input.params[0].x);
#ifdef MODEL_STAGE_PS
    clip(input.uv.x + 5.0f);
#endif
    //ぽんと大きくなってから、だんだん小さくなる
    float grow = saturate(progress / kPopEnd);
    float shrink = 1.0f - saturate((progress - kPopEnd) / (1.0f - kPopEnd));
    float size = grow * (2.0f - grow) * (0.4f + 0.6f * shrink);
    size = max(size, 0.001f);

    float turn = kTurn * progress;
    float turnCos = cos(turn);
    float turnSin = sin(turn);
    float2 board = (input.uv * 2.0f - 1.0f) / size;
    float2 spot = float2(board.x * turnCos - board.y * turnSin, board.x * turnSin + board.y * turnCos);

    float light = GlintRay(spot, float2(1.0f, 0.0f), kLongRay) + GlintRay(spot, float2(0.0f, 1.0f), kLongRay);
    light += GlintRay(spot, float2(0.7071f, 0.7071f), kShortRay) + GlintRay(spot, float2(0.7071f, -0.7071f), kShortRay);
    float core = 1.0f - smoothstep(kCoreRadius * 0.4f, kCoreRadius, length(spot));
    light = saturate(light + core);

    float alpha = light * shrink;
#ifdef MODEL_STAGE_PS
    clip(alpha - 0.01f);
#endif
    output.color = lerp(kEdgeColor, kGlintColor, saturate(light * 1.5f));
    output.alpha = alpha;
    output.enableLighting = false;
    output.emissive = output.color * 0.3f;
}
