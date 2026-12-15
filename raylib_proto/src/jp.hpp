#pragma once
// 日本語フォント共通 (Windows の system font を利用, 外部アセット不要)
#include "raylib.h"
#include <algorithm>
#include <string>
#include <vector>
#if defined(_WIN32)
// NOTE: <windows.h> 全体は raylib (Rectangle/CloseWindow/ShowCursor/DrawTextEx/PlaySound) と
//   衝突するため入れない。GetModuleFileNameA は kernel32 の常時宣言 (winbase.h) のみに頼る。
#ifndef _WINBASEAPI_
#define _WINBASEAPI_
typedef unsigned long DWORD;
typedef int BOOL;
#ifdef __cplusplus
extern "C" {
#endif
__declspec(dllimport) DWORD __stdcall GetModuleFileNameA(void *, char *, DWORD);
#ifdef __cplusplus
}
#endif
#endif
#endif

namespace jp {

// exe フォルダ (起動 CWD 非依存の資源解決用)。プロセス毎に 1 回だけ取得する。
inline std::string ExeDir() {
    static std::string dir;
    static bool done = false;
    if (!done) {
        done = true;
#if defined(_WIN32)
        char buf[1024];
        DWORD n = GetModuleFileNameA(nullptr, buf, (DWORD)sizeof(buf));
        if (n > 0 && n < sizeof(buf)) {
            std::string p(buf, buf + n);
            size_t s = p.find_last_of("\\/");
            if (s != std::string::npos) dir = p.substr(0, s);
        }
#endif
    }
    return dir;
}


// UTF-8 -> codepoint 列
inline std::vector<int> DecodeUtf8(const std::string &s) {
    std::vector<int> out;
    for (size_t i = 0; i < s.size();) {
        unsigned char c = (unsigned char)s[i];
        int cp = 0, len = 1;
        if ((c & 0x80) == 0) { cp = c; len = 1; }
        else if ((c & 0xE0) == 0xC0) { cp = c & 0x1F; len = 2; }
        else if ((c & 0xF0) == 0xE0) { cp = c & 0x0F; len = 3; }
        else if ((c & 0xF8) == 0xF0) { cp = c & 0x07; len = 4; }
        else { i++; continue; }
        if (i + len > s.size()) break;
        for (int k = 1; k < len; k++) cp = (cp << 6) | (s[i + k] & 0x3F);
        i += len;
        out.push_back(cp);
    }
    return out;
}

inline std::vector<int> Codepoints() {
    std::vector<int> cps;
    for (int c = 32; c <= 126; c++) cps.push_back(c); // ASCII

    // 実際のソースに現れる文字を全部拾う (豆腐防止の本命)
    // JP-MOJIBAKE-1: exe 相対を CWD 相対より先に試す (Desktop 等の外部 CWD から起動しても拾える)。
    //   論理ファイルは src/ 形に正規化し、exe 配下の 3 形 + 従来の CWD 3 形を順に試す。
    const char *files[] = {
        "overdrive.cpp", "g1_side.cpp", "forms.cpp", "texdraw.cpp", "g2_command.cpp", "g3_qte.cpp",
        "drama.cpp", "drama.hpp", "forms.hpp", "texdraw.hpp", "assets.cpp", "assets.hpp", "screen.cpp", "screen.hpp",
    };
    const char *srcs[] = {
        "src/overdrive.cpp", "src/g1_side.cpp", "src/forms.cpp", "src/texdraw.cpp", "src/g2_command.cpp", "src/g3_qte.cpp",
        "src/drama.cpp", "src/drama.hpp", "src/forms.hpp", "src/texdraw.hpp", "src/assets.cpp", "src/assets.hpp", "src/screen.cpp", "src/screen.hpp",
        "../src/overdrive.cpp", "../src/g1_side.cpp", "../src/forms.cpp", "../src/texdraw.cpp", "../src/g2_command.cpp", "../src/g3_qte.cpp",
        "../src/drama.cpp", "../src/drama.hpp", "../src/forms.hpp", "../src/texdraw.hpp", "../src/assets.cpp", "../src/assets.hpp", "../src/screen.cpp", "../src/screen.hpp",
        "raylib_proto/src/overdrive.cpp", "raylib_proto/src/g1_side.cpp", "raylib_proto/src/forms.cpp", "raylib_proto/src/texdraw.cpp", "raylib_proto/src/g2_command.cpp", "raylib_proto/src/g3_qte.cpp",
        "raylib_proto/src/drama.cpp", "raylib_proto/src/drama.hpp", "raylib_proto/src/forms.hpp", "raylib_proto/src/texdraw.hpp", "raylib_proto/src/assets.cpp", "raylib_proto/src/assets.hpp", "raylib_proto/src/screen.cpp", "raylib_proto/src/screen.hpp",
    };
    const std::string exe = ExeDir();
    auto scanFile = [&](const std::string &p) {
        if (!FileExists((char *)p.c_str())) return;
        char *txt = LoadFileText((char *)p.c_str());
        if (!txt) return;
        for (int cp : DecodeUtf8(std::string(txt))) {
            if (cp >= 32 && cp < 0x30000) cps.push_back(cp);
        }
        UnloadFileText(txt);
    };
    if (!exe.empty()) {
        for (auto f : files) {
            scanFile(exe + "/src/" + f);
            scanFile(exe + "/../src/" + f);
            scanFile(exe + "/raylib_proto/src/" + f);
        }
    }
    for (auto p : srcs) {
        scanFile(p);
    }
    // C3: drama JSON narration/speech text is drawn but was outside the src scan (e.g. U+6C88 rendered as ?).
    // Scan the same files DramaReadText can load (exe/drama/, exe/../docs/drama/, CWD docs/drama/, build/drama/ via ../).
    const char *dramaFiles[] = {"stage1.json", "stage2.json", "stage3.json", "assets.json"};
    const char *dramaDirs[] = {"drama/", "../docs/drama/", "../drama/", "", "../"}; // C3b: last two mirror DramaReadText "" and "../" (exe-direct / exe-parent bare filenames)
    if (!exe.empty()) {
        for (auto df : dramaFiles) for (auto dd : dramaDirs) scanFile(exe + "/" + dd + df);
    }
    const char *dramaCwd[] = {"docs/drama/stage1.json", "docs/drama/stage2.json", "docs/drama/stage3.json", "docs/drama/assets.json", "drama/stage1.json", "drama/stage2.json", "drama/stage3.json", "drama/assets.json"};
    for (auto p : dramaCwd) scanFile(p);

    // 走査に失敗しても主要語は出るようにフォールバック
    const std::string kanji =
        "白黒切替吸収極陽陰横撃破敵機体力速射撃強化選択決定開始終了警告危機回避突撃防御操作説明次前後左右上下弾幕命残秒得分連打成功失敗指令出迎防衛基地波浪費回復連射重装甲特攻守備援護命運分岐未来作戦会議況報告承認却下防空指揮官士気高揚反応集中拡散追尾貫通爆炎雷光氷結重力時空跳躍救難信号探知暗黒星雲銀河要塞決戦突入脱出帰還英雄伝説記録挑戦難易普通常上級達人列伝無敵万全準備完了了承諾否認待機用意始終幕勝敗上下前後内外大小多少強弱速遅高低長短明暗新旧寒暖暑涼晴曇雨雪風雲霧雷電光闇影音声画音楽効果設定変更保存読込削除作成墜被回時制回数個人全攻速運希絶勇心技知恵工夫努力勝栄挫再起復活蘇転輪因応善悪正邪真偽虚実表裏陰陽天地人神仏魔王姫子騎武忍侍海賊船長航海宙星空惑座航路針火装方位距離角度半径周囲面積体積重量圧温湿波高潮流気磁核融分結崩閃火氷撃刃土壁水束霧毒眠混惑魅石化老若巨微拡縮伸膨収回反並振脈鼓呼循吸排成発衰死喜怒哀楽愛憎悲歓離合去就存亡安危吉凶禍福得失損益加減乗除過適最善悪高低大中小長短最初終着出到着玉砕玉持千年万歳令和昭和平成大正明治東西南北中央発射命中砲台盾壁要撃滅全殲滅無傷完勝惜敗大破小破中破応急修理補給補充装填照準発動閃避運動性能限界突破臨界点火消火鎮火延焼類焼爆縮退散開閉鎖解放封印解除錠鍵扉窓鏡剣盾鎧兜弓矢槍斧槌鞭杖書巻軸旗幟狼虎龍鳳亀蛇蛙兎亀鳥魚貝虫蝶蜂蚊蝿蛾蟻蜂獣肉骨血涙汗息声咳笑泣叫喚歌踊舞踏段級位格格式礼儀作法所作振舞身振手振目配気配慮遠慮謙虚素直正直誠実勤勉努力忍耐辛抱我慢辛酸甘苦渋味香臭色艶輝煌瞬煌爛漫華麗荘厳厳粛静寂閑寂幽玄侘寂粋野暮洒落垢抜洗練円熟老練熟達巧妙精妙微妙絶妙奇妙妙味深奥淵源泉湧水流水滞留渦巻奔流急流清流濁流遡上遡行遡及波及波紋 ripple";
    auto k = DecodeUtf8(kanji);
    cps.insert(cps.end(), k.begin(), k.end());
    // 重複除去
    std::sort(cps.begin(), cps.end());
    cps.erase(std::unique(cps.begin(), cps.end()), cps.end());
    return cps;
}

inline Font Load(int fontSize = 96) {
    // 同梱TTFを最優先 (TTCはraylibのLoadFontExで読めないため)。実行場所に合わせて複数候補を見る。
    // JP-MOJIBAKE-1: exe 相対候補を CWD 相対より先に、Windows Fonts は最後尾のまま。
    std::vector<std::string> paths;
    const std::string exe = ExeDir();
    if (!exe.empty()) {
        paths.push_back(exe + "/assets/fonts/MPLUSRounded1c-Bold.ttf");
        paths.push_back(exe + "/raylib_proto/assets/fonts/MPLUSRounded1c-Bold.ttf");
        paths.push_back(exe + "/../assets/fonts/MPLUSRounded1c-Bold.ttf");
    }
    paths.push_back("assets/fonts/MPLUSRounded1c-Bold.ttf");
    paths.push_back("../assets/fonts/MPLUSRounded1c-Bold.ttf");
    paths.push_back("raylib_proto/assets/fonts/MPLUSRounded1c-Bold.ttf");
    paths.push_back("C:/Windows/Fonts/NotoSansJP-Bold.ttf");
    paths.push_back("C:/Windows/Fonts/NotoSansJP-Regular.ttf");
    paths.push_back("C:/Windows/Fonts/meiryo.ttc");
    paths.push_back("C:/Windows/Fonts/BIZ-UDGothicR.ttc");
    auto cps = Codepoints();
    for (auto &p : paths) {
        if (!FileExists((char *)p.c_str())) continue;
        Font f = LoadFontEx(p.c_str(), fontSize, cps.data(), (int)cps.size());
        if (f.texture.id != 0 && f.glyphCount > 100) { SetTextureFilter(f.texture, TEXTURE_FILTER_BILINEAR); return f; }
    }
    return GetFontDefault();
}

// READ-1: size-dependent outline (thick black edge). <24px=1, 24-35px=2, >=36px=3.
inline int OutlinePx(float size) { return (size >= 36.0f) ? 3 : (size >= 24.0f) ? 2 : 1; }
inline void Text(Font f, const char *s, float x, float y, float size, Color c) {
    const Color oc = {0, 0, 0, 255};
    const int px = OutlinePx(size);
    for (int dy = -px; dy <= px; dy++)
        for (int dx = -px; dx <= px; dx++) {
            if (dx == 0 && dy == 0) continue;
            if (px > 1 && dx != 0 && dy != 0 && (dx > 0) != (dy > 0) && (dx < 0) != (dy < 0)) continue; // keep N/S/E/W diagonals at mid distance only (corners stay square)
            DrawTextEx(f, s, {x + (float)dx, y + (float)dy}, size, 1.0f, oc);
        }
    DrawTextEx(f, s, {x, y}, size, 1.0f, c);
}
inline void TextC(Font f, const char *s, float cx, float y, float size, Color c) {
    Vector2 m = MeasureTextEx(f, s, size, 1.0f);
    float x = cx - m.x / 2;
    const Color oc = {0, 0, 0, 255};
    const int px = OutlinePx(size);
    for (int dy = -px; dy <= px; dy++)
        for (int dx = -px; dx <= px; dx++) {
            if (dx == 0 && dy == 0) continue;
            if (px > 1 && dx != 0 && dy != 0 && (dx > 0) != (dy > 0) && (dx < 0) != (dy < 0)) continue; // keep N/S/E/W diagonals at mid distance only (corners stay square)
            DrawTextEx(f, s, {x + (float)dx, y + (float)dy}, size, 1.0f, oc);
        }
    DrawTextEx(f, s, {x, y}, size, 1.0f, c);
}
} // namespace jp
