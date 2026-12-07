//カメラの方を向けた板に、パステルの5つのとがりの星か、ハートか、4つのとがりのキラキラを描く
//params[0].xは形で、0が星、1がハート、2がキラキラ
//params[0].yは濃さで、0で見えない
//params[0].zは形を回す度

static const float kOutline = 0.06f; //白いふちどりの太さ
static const float kSoft = 0.02f; //形のふちのぼかし
static const float3 kOutlineColor = float3(1.0f, 1.0f, 1.0f); //ふちどりの色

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

//pの長さの2乗
float PopLengthSquared(float2 p)
{
    return dot(p, p);
}

//5つのとがりの星の、ふちまでの近さで、内側がマイナス
float StarShape(float2 p, float radius, float inner)
{
    float angle = atan2(p.x, p.y);
    float sector = 6.28318f / 5.0f;
    float local = abs(frac(angle / sector + 0.5f) - 0.5f) * sector;
    float2 q = length(p) * float2(cos(local), sin(local));
    float2 tip = float2(radius, 0.0f);
    float2 valley = float2(inner * cos(sector * 0.5f), inner * sin(sector * 0.5f));
    float2 edge = valley - tip;
    float2 toPoint = q - tip;
    float along = clamp(dot(toPoint, edge) / dot(edge, edge), 0.0f, 1.0f);
    float gap = length(toPoint - edge * along);
    float side = edge.x * toPoint.y - edge.y * toPoint.x;
    return gap * sign(-side);
}

//下がとがったハートの、ふちまでの近さで、内側がマイナス。pは下のとがりが0で上が1くらい
float HeartShape(float2 p)
{
    p.x = abs(p.x);
    if (p.y + p.x > 1.0f)
    {
        return sqrt(PopLengthSquared(p - float2(0.25f, 0.75f))) - 0.35355f;
    }
    float toTop = PopLengthSquared(p - float2(0.0f, 1.0f));
    float toSide = PopLengthSquared(p - 0.5f * max(p.x + p.y, 0.0f));
    return sqrt(min(toTop, toSide)) * sign(p.x - p.y);
}

//4つのとがりのキラキラの、ふちまでの近さで、内側がマイナス
float SparkleShape(float2 p)
{
    float2 a = abs(p);
    float curve = pow(a.x, 0.5f) + pow(a.y, 0.5f);
    return (curve - 0.85f) * 0.5f;
}

void Surface(SurfaceInput input, inout SurfaceOutput output)
{
#ifdef MODEL_STAGE_PS
    clip(input.uv.x + 5.0f);
#endif
    float shape = input.params[0].x;
    float strength = saturate(input.params[0].y);
    float turn = radians(input.params[0].z);
    float2 p = input.uv * 2.0f - 1.0f;
    float2 turned = float2(p.x * cos(turn) - p.y * sin(turn), p.x * sin(turn) + p.y * cos(turn));

    //形ごとのふちまでの近さ
    float edge = StarShape(turned, 0.9f, 0.42f);
    if (shape > 1.5f)
    {
        edge = SparkleShape(turned);
    }
    else if (shape > 0.5f)
    {
        edge = HeartShape(turned * 1.15f + float2(0.0f, 0.55f)) / 1.15f;
    }

    //内側は色、そのまわりを白くふちどり、まん中を少し明るくする
    float inside = 1.0f - smoothstep(-kSoft, kSoft, edge);
    float outlined = 1.0f - smoothstep(kOutline - kSoft, kOutline + kSoft, edge);
    float3 color = lerp(kOutlineColor, output.color, inside);
    color = lerp(color, float3(1.0f, 1.0f, 1.0f), saturate(0.35f - length(turned) * 0.5f) * inside);
    float alpha = outlined * strength;
#ifdef MODEL_STAGE_PS
    clip(alpha - 0.01f);
#endif
    output.color = color;
    output.alpha = alpha;
    output.enableLighting = false;
    output.emissive = color * 0.25f;
}
