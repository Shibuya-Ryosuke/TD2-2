//カメラの方を向いた板に、へとへとのボスから飛ぶ汗のしずくを1つ描く
//丸い下側ととがった上側のしずくの形で、水色の体に青いふちと白い光を入れて、まんがの汗に見せる
//params[0].xはしずくの濃さ
//params[0].yはとがった方を向ける角度で、0で上、ふえるほど右回りのラジアン

static const float kBallCenter = -0.25f; //しずくの丸い所のまん中の高さ
static const float kBallRadius = 0.42f; //しずくの丸い所の半径
static const float kTipHeight = 0.78f; //しずくのとがった先の高さ
static const float kTipCurve = 1.4f; //とがった先へ細くなっていくふくらみ方
static const float kRimWidth = 0.1f; //青いふちの太さ
static const float kSoftEdge = 0.03f; //外のふちのぼかし
static const float2 kShineCenter = float2(-0.14f, -0.36f); //白い光のまん中
static const float kShineRadius = 0.11f; //白い光の半径
static const float3 kWaterColor = float3(0.62f, 0.9f, 1.0f); //しずくの水色
static const float3 kDeepColor = float3(0.38f, 0.72f, 1.0f); //しずくの下の濃い水色
static const float3 kRimColor = float3(0.2f, 0.45f, 0.9f); //ふちの青
static const float3 kShineColor = float3(1.0f, 1.0f, 1.0f); //光の白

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
    float strength = saturate(input.params[0].x);
    float angle = input.params[0].y;
#ifdef MODEL_STAGE_PS
    clip(input.uv.x + 5.0f);
#endif

    //とがった方が上になるように、板の中の位置を回す
    float2 board = input.uv * 2.0f - 1.0f;
    float turnCos = cos(angle);
    float turnSin = sin(angle);
    float2 turned = float2(board.x * turnCos - board.y * turnSin, board.x * turnSin + board.y * turnCos);

    //丸い所と、上へ細くなっていくとがった所を合わせた形の、外からの近さ
    float ball = length(turned - float2(0.0f, kBallCenter)) - kBallRadius;
    float rise = saturate((turned.y - kBallCenter) / (kTipHeight - kBallCenter));
    float halfWidth = kBallRadius * pow(1.0f - rise, kTipCurve);
    float above = step(kBallCenter, turned.y) * step(turned.y, kTipHeight);
    float tip = abs(turned.x) - halfWidth + (1.0f - above) * 10.0f;
    float shape = min(ball, tip);

    float body = smoothstep(kSoftEdge, -kSoftEdge, shape);
    float alpha = body * strength;
#ifdef MODEL_STAGE_PS
    clip(alpha - 0.01f);
#endif

    //下ほど濃い水色にして、ふちを青く、左上に白い光を入れる
    float3 color = lerp(kDeepColor, kWaterColor, saturate(turned.y * 0.8f + 0.5f));
    float rim = smoothstep(-kRimWidth, -kRimWidth * 0.5f, shape);
    color = lerp(color, kRimColor, rim);
    float shine = smoothstep(kShineRadius, kShineRadius * 0.6f, length(turned - kShineCenter));
    color = lerp(color, kShineColor, shine);
    output.color = color;
    output.alpha = alpha;
    output.enableLighting = false;
    output.emissive = color * 0.3f;
}
