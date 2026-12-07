//床にはめるお城のうち、カメラに近い手前と右の壁と、演出で見ている所の手前の壁だけを、半透明でうすく描く
//ほかの所は不透明のStageCastleが描くので、ここでは描かない。値の並びはStageCastleと同じ
//params[0].xはこの高さより上を描かない高さ
//params[0].yはこのZより手前を、手前の壁として透かすZ
//params[0].zは0より小さければ、手前と右の壁を透かすときの濃さに-1を掛けた値で、色の明るさは1
//params[0].zが0以上なら、色に掛ける明るさで、壁は透かさない。下の層は暗くするだけで透かさないので、2つを1つの値で渡す
//params[0].wはこのXより右だけを、手前の壁として透かすXで、手前の左はしの家は透かさない
//params[1].xはこのZより手前だけを、右の壁として透かすZで、右の奥の塔と家は透かさない
//params[1].yはこのXより右を、右の壁として透かすX
//params[1].zwは演出で見ている所のXZで、カメラからそこまでの間にある壁も透かす。Xが-9000より小さければ使わない

static const float kFocusRadius = 3.0f; //カメラから見ている所までの線からこの距離までの壁を透かす
static const float kFocusEnd = 0.9f; //見ている所の手前のこの割合までを透かす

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
    float wallAlpha = saturate(-input.params[0].z);
    output.alpha *= wallAlpha;
#ifdef MODEL_STAGE_PS
    //透かす壁だけを描く
    clip(CastleNear(input) - 0.5f);
    //旗を変えるときに透明にしたメッシュは描かない
    clip(output.alpha - 0.01f);
#endif
}
