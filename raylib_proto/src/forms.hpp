#pragma once
#include <string>
#include <vector>

// ---- mahjong forms logic (extracted from g1_side.cpp in Step2) ----
struct FormResult { int score; std::string name; std::string ura; int mentsu; int pairs; int tanyao; int role; int kokProgress; bool kokPair; };

extern const int KOKU_IDS[13];

int TileColor(int id);
int TileNum(int id);
const char *KanjiNum(int n);
const char *ColorName(int c);
std::vector<int> SortedTiles(const std::vector<int> &v);

const char *LoseReason(const FormResult &mine, const FormResult &boss);
const char *LoseReflect(const FormResult &mine, const FormResult &boss);
int CompareForm(const FormResult &a, const FormResult &b);
FormResult EvalForm(const std::vector<int> &tiles);
std::string TilesLine(const std::vector<int> &v);
std::vector<int> HandAfterDiscard(const std::vector<int>& hand14, int idx);
std::string HintFor(const std::vector<int> &mine, const std::vector<int> &cand);
int BestDiscardIdx(const std::vector<int> &hand14);
std::string BestHint(const std::vector<int> &mine, const int offer[9]);
void BestPair(const std::vector<int> &mine, const int offer[9], int &bi, int &bj);
std::string HintOneLine(const std::vector<int> &mine, const int offer[9]);
void DraftProgress(const FormResult &cur, const FormResult &prv, char out3[3][128]);
// CA-5: そろい検出(表示専用)。刻子(同牌3枚以上)と順子(同色3連続)に含まれる牌id集合を返す。EvalForm不変
bool SoloGroups(const std::vector<int> &hand, bool solo[34]);
