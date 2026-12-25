// Host test of start_mark_3ds.h: every kind of start, with the power cut at every step (also between the look, the create and the remove).
#include "start_mark_3ds.h"
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include <vector>
#include <thread>
struct Off {};
static bool card = false; static int step, cutAt, ops;     // card: the file is there
static void tick() { if (step++ == cutAt) throw Off{}; }   // the power goes just before this step
struct Files {
  bool exists() { tick(); ++ops; return card; }
  bool create() { tick(); ++ops; card = true; return true; }
  void remove() { tick(); ++ops; card = false; }
};
static int bad = 0;
#define CHECK(c, ...) do { if (!(c)) { if (++bad < 12) { std::printf("FAIL line %d: ", __LINE__); std::printf(__VA_ARGS__); std::puts(""); } } } while (0)
enum End { Freeze, Crash, QuitEarly, Play, Restart, RestartStuck, RestartRefused, Fatal, PlayQuit, Ends };
static const char* const kName[] = {"freeze", "crash", "quit early", "play, power off", "restart", "restart never came", "restart refused", "fatal line then exit", "play, quit"};
struct Out { bool log = false, began = false, shown = false, off = false; };
static Out start(End e, int cut) {
  Out o; step = 0; cutAt = cut; n3ds_start::Mark<Files> m; n3ds_start::Pictures p;
  try {
    o.log = m.begin(); o.began = true; tick();
    if (e == Restart || e == RestartStuck || e == RestartRefused) {
      m.restarting(); tick(); if (e == Restart) return o;
      m.restartFailed(); tick(); m.closing(); tick(); return o;
    }
    if (e == Fatal) { m.failed(); tick(); m.closing(); return o; }
    // the logos and a black load: frames, no stage
    for (unsigned f = 1; f <= 400; f += 15) if (m.armed() && p.shown("none", f)) CHECK(0, "pictures without a stage");
    if (e == Freeze || e == Crash) { tick(); return o; }
    if (e == QuitEarly) { m.closing(); tick(); return o; }
    for (unsigned f = 400; f < 700; f += 15) { if (m.armed() && p.shown("sea_T:44", f)) { CHECK(f >= 460, "too early %u", f); m.pictures(); o.shown = true; } }
    tick(); CHECK(o.shown, "no pictures");
    if (e == PlayQuit) { m.closing(); tick(); }
  } catch (Off) { o.off = true; }
  return o;
}
int main() {
  // each end after each earlier history, power cut at every step (-1: never)
  for (bool before : {false, true}) for (int e = 0; e < Ends; e++) for (int cut = -1; cut < 14; cut++) {
    card = before; ops = 0;
    const Out o = start(End(e), cut);
    CHECK(!o.began || o.log == before, "%s: log %d after mark %d", kName[e], o.log, before);
    bool want;   // the next start keeps a log
    if (!o.off) switch (e) {
      case Freeze: case Crash: case RestartStuck: case RestartRefused: case Fatal: want = true; break;
      case Restart: want = before; break;             // the start after the restart still has the earlier failure to look into
      default: want = false; }
    else if (card == before && !o.began) want = before;   // cut before anything was known
    else want = card;                                      // judged below
    CHECK(card == want, "%s before %d cut %d: mark %d", kName[e], before, cut, card);
    if (o.off && o.began && !o.shown && (e == Freeze || e == Crash)) CHECK(card, "%s cut %d: lost the mark", kName[e], cut);
    if (o.off && o.shown) CHECK(!card, "%s cut %d: a mark after the pictures", kName[e], cut);
    if (!before && e == PlayQuit && cut < 0) CHECK(ops == 3, "normal play: %d file operations", ops);
  }
  // the 178 MB title: each start from the HOME Menu is one short start that restarts and one real one
  card = false;
  CHECK(!start(Restart, -1).log && !start(Freeze, -1).log, "first try logs");
  CHECK(start(Restart, -1).log, "second try, before the restart"); CHECK(start(PlayQuit, -1).log, "second try: the start after the restart must log");
  CHECK(!start(Restart, -1).log && !start(PlayQuit, -1).log && !card, "third try logs again");
  // long random histories against a plain model
  std::srand(5); card = false; bool model = false;
  for (int i = 0; i < 200000; i++) {
    const End e = End(std::rand() % Ends); const Out o = start(e, -1);
    CHECK(o.log == model, "history %d", i);
    model = e == Freeze || e == Crash || e == RestartStuck || e == RestartRefused || e == Fatal || (e == Restart && model);
  }
  // the pictures (writer thread) and the exit (game thread) at the same moment: one remove
  for (int i = 0; i < 2000; i++) { step = 0; cutAt = -1; card = false; n3ds_start::Mark<Files> m; m.begin(); ops = 0;
    std::atomic<bool> go{false}; std::thread a([&] { while (!go) {} m.pictures(); }); go = true; m.closing(); a.join(); CHECK(!card && ops == 1, "race: %d", ops); }
  std::printf("start_mark: %d failures\n", bad); return bad != 0;
}
