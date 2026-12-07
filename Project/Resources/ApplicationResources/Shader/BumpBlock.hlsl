//積み木を下がすぼまった逆台形にして、ぷっくりしたクッションみたいに見せるたんこぶ
//面ごとに、まん中から見たふちへの近さを出し、ふちほど法線を外へ倒して丸く照らし、ふちを少し暗くしててっぺんにてかりを乗せる

static const float kCenterY = 0.916f; //積み木のモデルの原点からまん中までの高さ
static const float kTaperBottom = 0.55f; //上の面に対する下の面の幅の割合
static const float kPuffStart = 0.2f; //面のまん中からこの割合より外を丸くする
static const float kPuff = 1.1f; //ふちほど法線を外へ倒す強さ
static const float kEdgeShade = 0.22f; //ふちを暗くする割合
static const float3 kShineLight = float3(-0.35f, 0.85f, -0.4f); //てかりを出す光の向き
static const float kShininess = 36.0f; //てかりの小ささ
static const float kShineAmount = 0.55f; //てかりの明るさ
static const float kGlow = 0.12f; //暗くなりすぎないように足す自分の色の光

#define USE_CUSTOM_VERTEX
//面の向きに合わせて、面のまん中が0でふちが1か-1になる面の中の位置をUVにし、下ほど横を細くして逆台形にする
void Vertex(inout VertexInput v, ModelInstance instance)
{
    float3 p = v.position.xyz - float3(0.0f, kCenterY, 0.0f);
    float3 facing = abs(v.normal);
    float narrow = lerp(kTaperBottom, 1.0f, saturate(p.y * 0.5f + 0.5f));
    v.position.xz *= narrow;
    //横の面は下がすぼまった分だけ少し下を向く
    if (facing.y < 0.5f)
    {
        v.normal = normalize(float3(v.normal.x, -(1.0f - kTaperBottom) * 0.5f, v.normal.z));
    }
    float2 face = p.xy;
    if (facing.x > 0.5f)
    {
        face = p.zy;
    }
    else if (facing.y > 0.5f)
    {
        face = p.xz;
    }
    v.texcoord = face;
}

void Surface(SurfaceInput input, inout SurfaceOutput output)
{
    //面のまん中から見たふちへの近さで、角ほど大きい
    float2 face = input.uv;
    float2 outside = max(abs(face) - kPuffStart, 0.0f) / (1.0f - kPuffStart);
    float bend = saturate(length(outside));

    //画面の上での位置の変わり方から面の横と縦の向きを出し、ふちほど法線をそちらへ倒す
    float3 normal = input.normal;
#ifdef MODEL_STAGE_PS
    float3 dp1 = ddx(input.worldPosition);
    float3 dp2 = ddy(input.worldPosition);
    float2 du1 = ddx(face);
    float2 du2 = ddy(face);
    float det = du1.x * du2.y - du1.y * du2.x;
    if (abs(det) > 1e-8f)
    {
        float3 across = (dp1 * du2.y - dp2 * du1.y) / det;
        float3 upward = (dp2 * du1.x - dp1 * du2.x) / det;
        float3 spread = normalize(across) * face.x + normalize(upward) * face.y;
        normal = normalize(input.normal + spread * kPuff * bend);
    }
#endif
    output.normal = normal;

    //ふちを少し暗くして、てっぺんに白いてかりを乗せる
    output.color *= lerp(1.0f, 1.0f - kEdgeShade, bend * bend);
    float3 toCamera = normalize(gCameraPosition - input.worldPosition);
    float3 halfway = normalize(normalize(kShineLight) + toCamera);
    float shine = pow(saturate(dot(normal, halfway)), kShininess) * kShineAmount;
    output.emissive += output.color * kGlow + float3(1.0f, 1.0f, 1.0f) * shine;
}
