#ifndef PL_ENTRY_H_9021BC50
#define PL_ENTRY_H_9021BC50

#include <stdint.h>
#include <stddef.h>

#define PL_BUILD "playwright-mcp-2026-39bf91a1"
#define PL_VER "0.0.88"

struct pl_module;

int pl_init(void);
void pl_cleanup(void);
const char *pl_version(void);

#endif
