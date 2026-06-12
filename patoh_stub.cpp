// PaToH stub for the d4 Rust API.
//
// d4v2 is built flowCutter-only: PaToH is non-free, binary-only, and there is
// no arm64 macOS PaToH library. d4's default partial-order path is the
// tree-WIDTH tree decomposition (flowCutter); the PaToH partitioner is only
// reached via the non-default `tree-partition` option.
//
// These stubs satisfy the link-time references in src/partitioner/
// PartitionerPatoh.cpp without pulling in a real PaToH library. They are never
// called on the default path. If the PaToH partitioner is selected at runtime,
// the process aborts with a clear message. Replace this stub with a real
// libpatoh.a (Phase 2) to enable PaToH.
#include <cstdio>
#include <cstdlib>

#include "3rdParty/patoh/patoh.h"

static int patoh_stub_fail(const char *fn) {
  std::fprintf(stderr,
               "d4: the PaToH partitioner was requested, but this build is "
               "flowCutter-only and contains no PaToH (stub called: %s). Use "
               "the default tree-width / flow-cutter partial order instead.\n",
               fn);
  std::abort();
  return 0;
}

extern "C" {

int PaToH_Initialize_Parameters(PPaToH_Parameters, int, int) {
  return patoh_stub_fail("PaToH_Initialize_Parameters");
}

int PaToH_Alloc(PPaToH_Parameters, int, int, int, int *, int *, int *, int *) {
  return patoh_stub_fail("PaToH_Alloc");
}

int PaToH_Part(PPaToH_Parameters, int, int, int, int, int *, int *, int *,
               int *, float *, int *, int *, int *) {
  return patoh_stub_fail("PaToH_Part");
}

int PaToH_Free(void) { return patoh_stub_fail("PaToH_Free"); }

}  // extern "C"
