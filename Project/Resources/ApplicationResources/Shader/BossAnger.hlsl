//怒ったボスの体で、黒い目や線のほかを怒りの強さだけ赤くして、強い怒りではどくどく赤く光らせる
//params[0].xは怒りの強さで、0で元のまま、1でいちばん赤い
//params[0].yは段階が上がった瞬間のプンプンで、1から0へ減る
//params[0].zは形態が変わるときに白く光る強さで、0から1
//params[0].wは形態ごとに体のふちが光る強さで、params[1].xyzがその色

static const float3 kAngerRed = float3(0.95f, 0.12f, 0.08f); //怒った赤
static const float kInkLimit = 0.06f; //この明るさより暗い所は目や線の黒としてそのまま
static const float kMaxTint = 0.8f; //いちばん怒ったときに赤へ寄せる割合
static const float kGrainKeep = 1.3f; //木目の明るさの差を赤の中に残す強さ
static const float kPulseSpeed = 6.0f; //どくどく光る速さ
static const float kPulseGlow = 0.22f; //いちばん怒ったときのどくどくの明るさ
static const float kPuffGlow = 0.5f; //プンプンの瞬間の明るさ
static const float3 kFlashWhite = float3(1.0f, 0.97f, 1.0f); //形態が変わるときに光る白
static const float kFlashGlow = 0.6f; //白く光るときに足す明るさ
static const float kRimPower = 2.5f; //大きいほどふちの細い所だけ光る
static const float kRimPulseSpeed = 2.5f; //ふちの光がゆっくり明るくなったり暗くなったりする速さ

void Surface(SurfaceInput input, inout SurfaceOutput output)
{
    float anger = saturate(input.params[0].x);
    float puff = saturate(input.params[0].y);

    //黒い所は赤くしない
    float3 base = output.color;
    float bright = dot(base, float3(0.299f, 0.587f, 0.114f));
    float isSkin = smoothstep(kInkLimit, kInkLimit * 2.0f, bright);

    //木目の明るさを残したまま赤へ寄せる
    float3 red = kAngerRed * saturate(0.35f + bright * kGrainKeep);
    output.color = lerp(base, red, anger * kMaxTint * isSkin);

    //強く怒るほどどくどく光り、プンプンの瞬間はぱっと光る
    float pulse = 0.5f + 0.5f * sin(input.time * kPulseSpeed);
    output.emissive += kAngerRed * isSkin * (anger * anger * kPulseGlow * pulse + puff * kPuffGlow);

    //形態ごとに、カメラから見た体のふちをその形態の色でふんわり光らせる
    float rimStrength = input.params[0].w;
    if (rimStrength > 0.001f)
    {
        float3 toCamera = normalize(gCameraPosition - input.worldPosition);
        float facing = saturate(dot(normalize(input.normal), toCamera));
        float rim = pow(1.0f - facing, kRimPower);
        float rimPulse = 0.8f + 0.2f * sin(input.time * kRimPulseSpeed);
        output.emissive += input.params[1].xyz * rim * rimStrength * rimPulse;
    }

    //形態が変わるときは体じゅうを白く光らせる
    float flash = saturate(input.params[0].z);
    output.color = lerp(output.color, kFlashWhite, flash * 0.85f);
    output.emissive += kFlashWhite * flash * kFlashGlow;
}
