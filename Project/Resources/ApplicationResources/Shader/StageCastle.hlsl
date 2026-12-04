//床にはめるお城を描く
//下の層のお城は今の層の床にかからないように上を切り、カメラに近い手前と右の壁の近くにキャラがいるときはその壁を透かす
//params[0].xはこの高さより上を描かない高さ
//params[0].yはこのZより手前を手前の壁として透かすZ
//params[1].yはこのXより右を、カメラに近い右の壁として透かすX
//params[0].zは手前の壁の濃さ
//params[0].wは色に掛ける明るさで、下の層は暗くする
//params[1].xは全体の濃さで、ボスが落ちる間の上の層は床と同じだけ透ける
//params[1].zwは演出で見ている所のXZで、カメラからそこまでの間にある壁も透かす。Xが-9000より小さければ使わない

static const float kFocusRadius = 3.0f; //カメラから見ている所までの線からこの距離までの壁を透かす
static const float kFocusEnd = 0.9f; //見ている所の手前のこの割合までを透かす

void Surface(SurfaceInput input, inout SurfaceOutput output)
{
    float clipTop = input.params[0].x;
    float nearZ = input.params[0].y;
    float nearAlpha = input.params[0].z;
    float brightness = input.params[0].w;
    float fade = input.params[1].x;
#ifdef MODEL_STAGE_PS
    clip(clipTop - input.worldPosition.y);
#endif
    float nearX = input.params[1].y;
    float isNear = max(step(input.worldPosition.z, nearZ), step(nearX, input.worldPosition.x));

    //演出で見ている所があれば、カメラからそこまでの線の近くで、見ている所より手前の壁を透かす
    float2 focus = input.params[1].zw;
    if (focus.x > -9000.0f)
    {
        float2 eye = gCameraPosition.xz;
        float2 toFocus = focus - eye;
        float along = saturate(dot(input.worldPosition.xz - eye, toFocus) / max(dot(toFocus, toFocus), 0.0001f));
        float away = length(input.worldPosition.xz - (eye + toFocus * along));
        isNear = max(isNear, step(away, kFocusRadius) * step(along, kFocusEnd));
    }
    output.color *= brightness;
    output.alpha *= fade * lerp(1.0f, nearAlpha, isNear);
#ifdef MODEL_STAGE_PS
    //旗を変えるときに透明にしたメッシュは、うしろのプレイヤーの旗を隠さないように描かない
    clip(output.alpha - 0.01f);
#endif
}
