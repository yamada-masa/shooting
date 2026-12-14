#include "assets.hpp"
#include "jp.hpp"

#include <deque>
#include <filesystem>
#include <string>

Texture2D texBg = {0};
Texture2D texBgVoidCore = {0};
Texture2D texLogo = {0};
Texture2D texBoss = {0};
Texture2D texBossBattle = {0};
Texture2D texCgSink = {0};
Texture2D texRina = {0};
Texture2D texRival = {0};
Texture2D texRinaSmile = {0};
Texture2D texRinaAngry = {0};
Texture2D texRinaSad = {0};
Texture2D texRivalAngry = {0};
Texture2D texRivalSmile = {0};
Texture2D texRinaSerious = {0};
Texture2D texNebula = {0};
Texture2D texTileR = {0};
Texture2D texTileB = {0};
Texture2D texTileG = {0};
Texture2D texTileP = {0};
Texture2D texSelf = {0};
Texture2D texEn0 = {0};
Texture2D texEn1 = {0};
Texture2D texEn2 = {0};
Texture2D texVignette = {0};

bool hasBg = false;
bool hasBgVoidCore = false;
bool hasLogo = false;
bool hasBoss = false;
bool hasBossBattle = false;
bool hasCgSink = false;
bool hasRina = false;
bool hasRival = false;
bool hasRinaSmile = false;
bool hasRinaAngry = false;
bool hasRinaSad = false;
bool hasRivalAngry = false;
bool hasRivalSmile = false;
bool hasRinaSerious = false;
bool hasNebula = false;
bool hasTileR = false;
bool hasTileB = false;
bool hasTileG = false;
bool hasTileP = false;
bool hasSelf = false;
bool hasEn0 = false;
bool hasEn1 = false;
bool hasEn2 = false;
bool hasVignette = false;

Sound seDecide = {0};
Sound seDraft = {0};
Sound seLaser = {0};
Sound seBomb = {0};
Sound seShow = {0};
bool hasSeDecide = false;
bool hasSeDraft = false;
bool hasSeLaser = false;
bool hasSeBomb = false;
bool hasSeShow = false;

Music bgm = {0};
bool hasBgm = false;
bool hasAudio = false;

void SaveShot(const char *name) {
    Image img = LoadImageFromScreen();
    std::filesystem::create_directories("shots");
    ExportImage(img, TextFormat("shots/%s", name));
    UnloadImage(img);
}

void LoadAssets() {
    const std::string exeDir = jp::ExeDir();
    auto withExe = [&](const char *c) -> const std::string & { static thread_local std::deque<std::string> reg; reg.emplace_back(exeDir.empty() ? std::string(c) : exeDir + "/" + c); return reg.back(); };
    // JP-MOJIBAKE-1: withExe/withExeUp は deque レジストリ保持 (要素参照安定) のため .c_str() を候補配列に入れても寿命切れしない。旧 CWD 候補の順序/欠落時挙動は不変。
    auto withExeUp = [&](const char *c) -> const std::string & { static thread_local std::deque<std::string> reg; reg.emplace_back(exeDir.empty() ? std::string(c) : exeDir + "/../" + c); return reg.back(); };

    {
        const char *cands[] = {
            withExe("raylib_proto/assets/img/bg_v2.png").c_str(),
            withExe("assets/img/bg_v2.png").c_str(),
            withExeUp("assets/img/bg_v2.png").c_str(),
            "raylib_proto/assets/img/bg_v2.png",
            "assets/img/bg_v2.png",
            "img/bg_v2.png",
        };
        for (auto p : cands) if (FileExists((char *)p)) { texBg = LoadTexture(p); hasBg = (texBg.id != 0); break; }
    }

    {
        const char *candsVC[] = {
            withExe("raylib_proto/assets/img/bg_void_core.png").c_str(),
            withExe("assets/img/bg_void_core.png").c_str(),
            withExeUp("assets/img/bg_void_core.png").c_str(),
            "raylib_proto/assets/img/bg_void_core.png",
            "assets/img/bg_void_core.png",
            "img/bg_void_core.png",
        };
        for (auto p : candsVC) if (FileExists((char *)p)) { texBgVoidCore = LoadTexture(p); hasBgVoidCore = (texBgVoidCore.id != 0); break; }
    }
    // 受入アセット2: タイトルロゴ (無ければ文字タイトル既存のまま)
    {
        const char *cands[] = {
            withExe("raylib_proto/assets/img/title_logo.png").c_str(),
            withExe("assets/img/title_logo.png").c_str(),
            withExeUp("assets/img/title_logo.png").c_str(),
            "raylib_proto/assets/img/title_logo.png",
            "assets/img/title_logo.png",
            "img/title_logo.png",
        };
        for (auto p : cands) if (FileExists((char *)p)) { texLogo = LoadTexture(p); hasLogo = (texLogo.id != 0); break; }
    }
    // 受入アセット3: 敵旗艦 (無ければ矩形旗艦既存のまま)
    {
        const char *cands[] = {
            withExe("raylib_proto/assets/img/boss_flagship_soft.png").c_str(),
            withExe("assets/img/boss_flagship_soft.png").c_str(),
            withExeUp("assets/img/boss_flagship_soft.png").c_str(),
            "raylib_proto/assets/img/boss_flagship_soft.png",
            "assets/img/boss_flagship_soft.png",
            "img/boss_flagship_soft.png",
        };
        for (auto p : cands) if (FileExists((char *)p)) { texBoss = LoadTexture(p); hasBoss = (texBoss.id != 0); break; }
    }
    // ASSET-1: 戦闘ボス本体 (boss_battle_v2.png・赤重装甲512x256)。戦闘描画用・予告/旗艦はtexBossのまま
    {
        const char *candsB[] = {
            withExe("raylib_proto/assets/img/boss_battle_v2.png").c_str(),
            withExe("assets/img/boss_battle_v2.png").c_str(),
            withExeUp("assets/img/boss_battle_v2.png").c_str(),
            "raylib_proto/assets/img/boss_battle_v2.png",
            "assets/img/boss_battle_v2.png",
            "img/boss_battle_v2.png",
        };
        for (auto p : candsB) if (FileExists((char *)p)) { texBossBattle = LoadTexture(p); hasBossBattle = (texBossBattle.id != 0); break; }
    }
    {
        const char *candsS[] = {
            withExe("raylib_proto/assets/img/cg_s1_flagship_sink.png").c_str(),
            withExe("assets/img/cg_s1_flagship_sink.png").c_str(),
            withExeUp("assets/img/cg_s1_flagship_sink.png").c_str(),
            "raylib_proto/assets/img/cg_s1_flagship_sink.png",
            "assets/img/cg_s1_flagship_sink.png",
            "img/cg_s1_flagship_sink.png",
        };
        for (auto p : candsS) if (FileExists((char *)p)) { texCgSink = LoadTexture(p); hasCgSink = (texCgSink.id != 0); break; }
    }
    // FB対応: 生成アセットの顔グラ結線（STORYブリーフィング／DEBRIEFデブリーフィング用）。無ければ文字のみ既存のまま
    {
        const char *candsR[] = {withExe("raylib_proto/assets/img/op_rina_normal.png").c_str(), withExe("assets/img/op_rina_normal.png").c_str(), withExeUp("assets/img/op_rina_normal.png").c_str(), "raylib_proto/assets/img/op_rina_normal.png", "assets/img/op_rina_normal.png", "img/op_rina_normal.png"};
        for (auto p : candsR) if (FileExists((char *)p)) { texRina = LoadTexture(p); hasRina = (texRina.id != 0); break; }
        const char *candsV[] = {withExe("raylib_proto/assets/img/rival_normal.png").c_str(), withExe("assets/img/rival_normal.png").c_str(), withExeUp("assets/img/rival_normal.png").c_str(), "raylib_proto/assets/img/rival_normal.png", "assets/img/rival_normal.png", "img/rival_normal.png"};
        for (auto p : candsV) if (FileExists((char *)p)) { texRival = LoadTexture(p); hasRival = (texRival.id != 0); break; }
        const char *cRS[] = {withExe("raylib_proto/assets/img/op_rina_smile.png").c_str(), withExe("assets/img/op_rina_smile.png").c_str(), withExeUp("assets/img/op_rina_smile.png").c_str(), "raylib_proto/assets/img/op_rina_smile.png", "assets/img/op_rina_smile.png", "img/op_rina_smile.png"};
        for (auto p : cRS) if (FileExists((char *)p)) { texRinaSmile = LoadTexture(p); hasRinaSmile = (texRinaSmile.id != 0); break; }
        const char *cRA[] = {withExe("raylib_proto/assets/img/op_rina_angry.png").c_str(), withExe("assets/img/op_rina_angry.png").c_str(), withExeUp("assets/img/op_rina_angry.png").c_str(), "raylib_proto/assets/img/op_rina_angry.png", "assets/img/op_rina_angry.png", "img/op_rina_angry.png"};
        for (auto p : cRA) if (FileExists((char *)p)) { texRinaAngry = LoadTexture(p); hasRinaAngry = (texRinaAngry.id != 0); break; }
        const char *cRSe[] = {withExe("raylib_proto/assets/img/rina_serious.png").c_str(), withExe("assets/img/rina_serious.png").c_str(), withExeUp("assets/img/rina_serious.png").c_str(), "raylib_proto/assets/img/rina_serious.png", "assets/img/rina_serious.png", "img/rina_serious.png"};
        for (auto p : cRSe) if (FileExists((char *)p)) { texRinaSerious = LoadTexture(p); hasRinaSerious = (texRinaSerious.id != 0); break; }
        const char *cRSd[] = {withExe("raylib_proto/assets/img/op_rina_sad.png").c_str(), withExe("assets/img/op_rina_sad.png").c_str(), withExeUp("assets/img/op_rina_sad.png").c_str(), "raylib_proto/assets/img/op_rina_sad.png", "assets/img/op_rina_sad.png", "img/op_rina_sad.png"};
        for (auto p : cRSd) if (FileExists((char *)p)) { texRinaSad = LoadTexture(p); hasRinaSad = (texRinaSad.id != 0); break; }
        const char *cVA[] = {withExe("raylib_proto/assets/img/rival_angry.png").c_str(), withExe("assets/img/rival_angry.png").c_str(), withExeUp("assets/img/rival_angry.png").c_str(), "raylib_proto/assets/img/rival_angry.png", "assets/img/rival_angry.png", "img/rival_angry.png"};
        for (auto p : cVA) if (FileExists((char *)p)) { texRivalAngry = LoadTexture(p); hasRivalAngry = (texRivalAngry.id != 0); break; }
        const char *cVS[] = {withExe("raylib_proto/assets/img/rival_smile.png").c_str(), withExe("assets/img/rival_smile.png").c_str(), withExeUp("assets/img/rival_smile.png").c_str(), "raylib_proto/assets/img/rival_smile.png", "assets/img/rival_smile.png", "img/rival_smile.png"};
        for (auto p : cVS) if (FileExists((char *)p)) { texRivalSmile = LoadTexture(p); hasRivalSmile = (texRivalSmile.id != 0); break; }
    }
    // DRAMA-1 R3差し替え点: JSON優先。bg_nebula→texNebula（新規ロード）, bg_space_richは既存texBgを流用）。解放は順序の隅にあるUnloadTexture群へ。
    {
        const char *candsN[] = {withExe("raylib_proto/assets/img/bg_nebula.png").c_str(), withExe("assets/img/bg_nebula.png").c_str(), withExeUp("assets/img/bg_nebula.png").c_str(), "raylib_proto/assets/img/bg_nebula.png", "assets/img/bg_nebula.png", "img/bg_nebula.png"};
        for (auto p : candsN) if (FileExists((char *)p)) { texNebula = LoadTexture(p); hasNebula = (texNebula.id != 0); break; }
    }
    // FB対応: 生成タイル結線（自機・敵・チップ描画の仮矩形置換用）。無ければ矩形既存のまま
    {
        const char *cR[] = {withExe("raylib_proto/assets/img/tile_red.png").c_str(), withExe("assets/img/tile_red.png").c_str(), withExeUp("assets/img/tile_red.png").c_str(), "raylib_proto/assets/img/tile_red.png", "assets/img/tile_red.png", "img/tile_red.png"};
        for (auto p : cR) if (FileExists((char *)p)) { texTileR = LoadTexture(p); hasTileR = (texTileR.id != 0); break; }
        const char *cB[] = {withExe("raylib_proto/assets/img/tile_blue.png").c_str(), withExe("assets/img/tile_blue.png").c_str(), withExeUp("assets/img/tile_blue.png").c_str(), "raylib_proto/assets/img/tile_blue.png", "assets/img/tile_blue.png", "img/tile_blue.png"};
        for (auto p : cB) if (FileExists((char *)p)) { texTileB = LoadTexture(p); hasTileB = (texTileB.id != 0); break; }
        const char *cG[] = {withExe("raylib_proto/assets/img/tile_green.png").c_str(), withExe("assets/img/tile_green.png").c_str(), withExeUp("assets/img/tile_green.png").c_str(), "raylib_proto/assets/img/tile_green.png", "assets/img/tile_green.png", "img/tile_green.png"};
        for (auto p : cG) if (FileExists((char *)p)) { texTileG = LoadTexture(p); hasTileG = (texTileG.id != 0); break; }
        const char *cP[] = {withExe("raylib_proto/assets/img/tile_purple.png").c_str(), withExe("assets/img/tile_purple.png").c_str(), withExeUp("assets/img/tile_purple.png").c_str(), "raylib_proto/assets/img/tile_purple.png", "assets/img/tile_purple.png", "img/tile_purple.png"};
        for (auto p : cP) if (FileExists((char *)p)) { texTileP = LoadTexture(p); hasTileP = (texTileP.id != 0); break; }
        const char *cS[] = {withExe("raylib_proto/assets/img/self_fighter_v3.png").c_str(), withExe("assets/img/self_fighter_v3.png").c_str(), withExeUp("assets/img/self_fighter_v3.png").c_str(), "raylib_proto/assets/img/self_fighter_v3.png", "assets/img/self_fighter_v3.png", "img/self_fighter_v3.png"};
        for (auto p : cS) if (FileExists((char *)p)) { texSelf = LoadTexture(p); hasSelf = (texSelf.id != 0); break; }
        const char *cE0[] = {withExe("raylib_proto/assets/img/enemy_0_v2.png").c_str(), withExe("assets/img/enemy_0_v2.png").c_str(), withExeUp("assets/img/enemy_0_v2.png").c_str(), "raylib_proto/assets/img/enemy_0_v2.png", "assets/img/enemy_0_v2.png", "img/enemy_0_v2.png"};
        for (auto p : cE0) if (FileExists((char *)p)) { texEn0 = LoadTexture(p); hasEn0 = (texEn0.id != 0); break; }
        const char *cE1[] = {withExe("raylib_proto/assets/img/enemy_1_v2.png").c_str(), withExe("assets/img/enemy_1_v2.png").c_str(), withExeUp("assets/img/enemy_1_v2.png").c_str(), "raylib_proto/assets/img/enemy_1_v2.png", "assets/img/enemy_1_v2.png", "img/enemy_1_v2.png"};
        for (auto p : cE1) if (FileExists((char *)p)) { texEn1 = LoadTexture(p); hasEn1 = (texEn1.id != 0); break; }
        const char *cE2[] = {withExe("raylib_proto/assets/img/enemy_2_v2.png").c_str(), withExe("assets/img/enemy_2_v2.png").c_str(), withExeUp("assets/img/enemy_2_v2.png").c_str(), "raylib_proto/assets/img/enemy_2_v2.png", "assets/img/enemy_2_v2.png", "img/enemy_2_v2.png"};
        for (auto p : cE2) if (FileExists((char *)p)) { texEn2 = LoadTexture(p); hasEn2 = (texEn2.id != 0); break; }
        const char *cVg[] = {withExe("raylib_proto/assets/img/vignette.png").c_str(), withExe("assets/img/vignette.png").c_str(), withExeUp("assets/img/vignette.png").c_str(), "raylib_proto/assets/img/vignette.png", "assets/img/vignette.png", "img/vignette.png"};
        for (auto p : cVg) if (FileExists((char *)p)) { texVignette = LoadTexture(p); hasVignette = (texVignette.id != 0); break; }
    }
    // 受入アセット4: SE/BGM (無ければ無音のまま。AudioDevice必須化しない)
    {
        const char *seC[][2] = {
            {"raylib_proto/assets/se/se_decide.wav", "decide"},
            {"raylib_proto/assets/se/se_draft.wav", "draft"},
            {"raylib_proto/assets/se/se_laser.wav", "laser"},
            {"raylib_proto/assets/se/se_bomb.wav", "bomb"},
            {"raylib_proto/assets/se/se_showdown.wav", "show"},
        };
        bool anySe = false;
        for (auto &e : seC) if (FileExists((char *)e[0]) || FileExists((char *)withExe(e[0]).c_str()) || FileExists((char *)withExeUp(e[0]).c_str())) { anySe = true; break; }
        const char *bgmC[] = {withExe("raylib_proto/assets/bgm/bgm_stage_5min.ogg").c_str(), withExe("assets/bgm/bgm_stage_5min.ogg").c_str(), withExeUp("assets/bgm/bgm_stage_5min.ogg").c_str(), withExe("raylib_proto/assets/bgm/bgm_battle.ogg").c_str(), withExe("assets/bgm/bgm_battle.ogg").c_str(), withExeUp("assets/bgm/bgm_battle.ogg").c_str(), withExe("raylib_proto/assets/bgm/bgm_main.wav").c_str(), withExe("assets/bgm/bgm_main.wav").c_str(), withExeUp("assets/bgm/bgm_main.wav").c_str(), "raylib_proto/assets/bgm/bgm_stage_5min.ogg", "raylib_proto/assets/bgm/bgm_battle.ogg", "raylib_proto/assets/bgm/bgm_main.wav", "assets/bgm/bgm_main.wav", "bgm/bgm_main.wav"}; // CY-1(3): 通し5分優先・フェードつなぎなし (JP-MOJIBAKE-1: exe 相対を先行)
        bool anyBgm = false;
        for (auto p : bgmC) if (FileExists((char *)p)) { anyBgm = true; break; }
        if (anySe || anyBgm) {
            InitAudioDevice();
            hasAudio = IsAudioDeviceReady();
        }
        if (hasAudio) {
            auto loadSe = [&](const char *p, Sound &s) -> bool {
                std::string e1 = withExe(p);
                if (FileExists((char *)e1.c_str())) { s = LoadSound(e1.c_str()); return true; }
                std::string e2 = withExeUp(p);
                if (FileExists((char *)e2.c_str())) { s = LoadSound(e2.c_str()); return true; }
                const char *alt[3] = {p, nullptr, nullptr};
                std::string altStr;
                std::string a = p;
                // raylib_proto/ 付き→無しの代替も見る
                if (a.rfind("raylib_proto/", 0) == 0) { altStr = a.substr(13); alt[1] = altStr.c_str(); }
                for (int i = 0; i < 3 && alt[i]; i++) if (FileExists((char *)alt[i])) { s = LoadSound(alt[i]); return true; }
                return false;
            };
            hasSeDecide = loadSe("raylib_proto/assets/se/se_decide.wav", seDecide);
            hasSeDraft = loadSe("raylib_proto/assets/se/se_draft.wav", seDraft);
            hasSeLaser = loadSe("raylib_proto/assets/se/se_laser.wav", seLaser);
            hasSeBomb = loadSe("raylib_proto/assets/se/se_bomb.wav", seBomb);
            hasSeShow = loadSe("raylib_proto/assets/se/se_showdown.wav", seShow);
            for (auto p : bgmC) if (FileExists((char *)p)) { bgm = LoadMusicStream(p); hasBgm = true; break; }
            if (hasBgm) { SetMusicVolume(bgm, 0.5f); PlayMusicStream(bgm); }
        }
    }
}

void UnloadAssets() {
    if (hasBg) UnloadTexture(texBg);
    if (hasBgVoidCore) UnloadTexture(texBgVoidCore);
    if (hasLogo) UnloadTexture(texLogo);
    if (hasBoss) UnloadTexture(texBoss);
    if (hasBossBattle) UnloadTexture(texBossBattle);
    if (hasCgSink) UnloadTexture(texCgSink);
    if (hasRina) UnloadTexture(texRina);
    if (hasRival) UnloadTexture(texRival);
    if (hasRinaSmile) UnloadTexture(texRinaSmile);
    if (hasRinaAngry) UnloadTexture(texRinaAngry);
    if (hasRinaSerious) UnloadTexture(texRinaSerious);
    if (hasRinaSad) UnloadTexture(texRinaSad);
    if (hasRivalAngry) UnloadTexture(texRivalAngry);
    if (hasRivalSmile) UnloadTexture(texRivalSmile);
    if (hasNebula) UnloadTexture(texNebula);
    if (hasTileR) UnloadTexture(texTileR);
    if (hasTileB) UnloadTexture(texTileB);
    if (hasTileG) UnloadTexture(texTileG);
    if (hasTileP) UnloadTexture(texTileP);
    if (hasSelf) UnloadTexture(texSelf);
    if (hasEn0) UnloadTexture(texEn0);
    if (hasEn1) UnloadTexture(texEn1);
    if (hasEn2) UnloadTexture(texEn2);
    if (hasVignette) UnloadTexture(texVignette);
    if (hasAudio) {
        if (hasSeDecide) UnloadSound(seDecide);
        if (hasSeDraft) UnloadSound(seDraft);
        if (hasSeLaser) UnloadSound(seLaser);
        if (hasSeBomb) UnloadSound(seBomb);
        if (hasSeShow) UnloadSound(seShow);
        if (hasBgm) UnloadMusicStream(bgm);
        CloseAudioDevice();
    }
}
