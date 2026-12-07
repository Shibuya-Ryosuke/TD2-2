//床にはめるお城を描く
//下の層のお城は今の層の床にかからないように上を切る
//カメラに近い手前と右の壁を透かすときは、その壁はここでは描かず、半透明で描くStageCastleNearに任せる
//params[0].xはこの高さより上を描かない高さ
//params[0].yはこのZより手前を、手前の壁として透かすZ
//params[0].zは0より小さければ、手前と右の壁を透かすときの濃さに-1を掛けた値で、色の明るさは1
//params[0].zが0以上なら、色に掛ける明るさで、壁は透かさない。下の層は暗くするだけで透かさないので、2つを1つの値で渡す
//params[0].wはこのXより右だけを、手前の壁として透かすXで、手前の左はしの家は透かさない
//params[1].xはこのZより手前だけを、右の壁として透かすZで、右の奥の塔と家は透かさない
//params[1].yはこのXより右を、右の壁として透かすX
//params[1].zwは演出で見ている所のXZで、カメラからそこまでの間にある壁も透かす。Xが-9000より小さければ使わない
//お城を下から積み上げている間は、params[0].xに積み上がった高さへkBuildMarkを足して渡し、その高さの所をパステルにキラキラ光らせる

static const float kFocusRadius = 3.0f; //カメラから見ている所までの線からこの距離までの壁を透かす
static const float kFocusEnd = 0.9f; //見ている所の手前のこの割合までを透かす
static const float kBuildMark = 30000.0f; //積み上げている間に高さへ足す印
static const float kBuildMarkMin = 20000.0f; //これより大きくkBuildMark*2より小さければ積み上げている間
static const float kBuildEdge = 0.6f; //積み上がるふちの光る幅
static const float kBuildGlow = 1.4f; //積み上がるふちの光の強さ
static const float kBuildHueScale = 0.05f; //横へ進むと色相が変わる量
static const float kBuildHueSpeed = 0.6f; //1秒に色相が流れる量

//params[0].xから描く高さと、積み上げている間かを取り出す
float CastleClipTop(SurfaceInput input, out float isBuilding)
{
    float top = input.params[0].x;
    isBuilding = step(kBuildMarkMin, top) * step(top, kBuildMark * 2.0f);
    return top - kBuildMark * isBuilding;
}

//積み上がるふちの、パステルの虹色の光
float3 CastleBuildGlow(SurfaceInput input, float clipTop)
{
    float h = frac((input.worldPosition.x + input.worldPosition.z) * kBuildHueScale + gTime * kBuildHueSpeed);
    float3 rgb = saturate(float3(abs(h * 6.0f - 3.0f) - 1.0f, 2.0f - abs(h * 6.0f - 2.0f), 2.0f - abs(h * 6.0f - 4.0f)));
    float3 pastel = 0.55f + 0.45f * rgb;
    float edge = 1.0f - saturate((clipTop - input.worldPosition.y) / kBuildEdge);
    return pastel * edge * edge * kBuildGlow;
}


//透かす壁の所なら1、ちがえば0
float CastleNear(SurfaceInput input)
{
    float3 world = input.worldPosition;
    float front = step(world.z, input.params[0].y) * step(input.params[0].w, world.x);
    float right = step(input.params[1].y, world.x) * step(world.z, input.params[1].x);
    float isNear = max(front, right);

    //演出で見ている所があれば、カメラからそこまでの線の近くで、見ている所より手前の壁を透かす
    float2 focus = input.params[1].zw;
    if (focus.x > -9000.0f)
    {
        float2 eye = gCameraPosition.xz;
        float2 toFocus = focus - eye;
        float along = saturate(dot(world.xz - eye, toFocus) / max(dot(toFocus, toFocus), 0.0001f));
        float away = length(world.xz - (eye + toFocus * along));
        isNear = max(isNear, step(away, kFocusRadius) * step(along, kFocusEnd));
    }
    return isNear;
}

void Surface(SurfaceInput input, inout SurfaceOutput output)
{
    float shade = input.params[0].z;
    float isBuilding = 0.0f;
    float clipTop = CastleClipTop(input, isBuilding);
#ifdef MODEL_STAGE_PS
    clip(clipTop - input.worldPosition.y);
#endif
    //積み上げている間は、積み上がるふちをキラキラ光らせる
    output.emissive += CastleBuildGlow(input, clipTop) * isBuilding;
    //透かさないときは明るさを掛ける
    if (shade >= 0.0f)
    {
        output.color *= shade;
    }
#ifdef MODEL_STAGE_PS
    //透かす壁は、半透明で描くもう1つのお城に任せて、ここでは描かない
    if (shade < 0.0f)
    {
        clip(0.5f - CastleNear(input));
    }
    //旗を変えるときに透明にしたメッシュは、うしろのプレイヤーの旗を隠さないように描かない
    clip(output.alpha - 0.01f);
#endif
}
