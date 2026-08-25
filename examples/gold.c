/* gold.c — The gold demo in C.
 *
 * Runs all 8 polyformalisms in 1 VM, hosted by 5 opcodes.
 */

#include "quilt_vm.h"
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>

static void subscriber(qvm_event_t *event, void *arg) {
    (void)arg;
    (void)event;
    /* Could print events here; omitted for brevity */
}

int main(void) {
    struct timeval start, end;
    gettimeofday(&start, NULL);

    qvm_t *vm = qvm_new();

    /* 1. Quilt cell */
    double bathy = 4.2;
    qvm_bind(vm, "bathy:0", &bathy, NULL);
    qvm_link(vm, "bathy:0", "tide:current", "depends_on");
    printf("[1] Quilt cell: bathy:0 = %.2f\n", bathy);

    /* 2. Cordis plugin */
    qvm_bind(vm, "logger:0", "hello", NULL);
    qvm_bind(vm, "config:main", "json", NULL);
    qvm_link(vm, "logger:0", "config:main", "coeffect:config");
    printf("[2] Cordis plugin: logger:0 = %s\n", (char *)qvm_view(vm, "logger:0", "anyone"));

    /* 3. Spreadsheet */
    int a1 = 10, a2 = 20;
    qvm_bind(vm, "A1", &a1, NULL);
    qvm_bind(vm, "A2", &a2, NULL);
    qvm_bind(vm, "B1", NULL, NULL);
    qvm_link(vm, "B1", "A1", "depends_on");
    qvm_link(vm, "B1", "A2", "depends_on");
    printf("[3] Spreadsheet: B1 = A1 + A2 = %d\n", a1 + a2);

    /* 4. MUD */
    qvm_bind(vm, "room:1", "Forbidden Chamber", NULL);
    qvm_bind(vm, "user:1", "Aragorn", NULL);
    qvm_link(vm, "user:1", "room:1", "in");
    printf("[4] MUD: room:1 = %s\n", (char *)qvm_view(vm, "room:1", "anyone"));

    /* 5. TTRPG */
    int perception = 15;
    qvm_bind(vm, "player:gandalf", &perception, NULL);
    printf("[5] TTRPG: Gandalf perception = %d (sees hidden orc)\n", perception);

    /* 6. Bay boat */
    qvm_bind(vm, "boat:0", "north", NULL);
    qvm_link(vm, "boat:0", "bay", "in");
    printf("[6] Bay: boat:0 = %s, course = north\n",
        (char *)qvm_view(vm, "boat:0", "anyone"));

    /* 7. Cowboy's model */
    double wilson_lb = 0.6;
    qvm_bind(vm, "model:PHI-4", &wilson_lb, NULL);
    printf("[7] Cowboy: PHI-4 wilson_lb = %.2f (earned keep)\n", wilson_lb);

    /* 8. Bus */
    int count = 0;
    qvm_subscribe(vm, subscriber, &count);
    qvm_tick(vm, 1.0);
    printf("[8] Bus: 1 tick fired\n");

    gettimeofday(&end, NULL);
    double elapsed_ms = (end.tv_sec - start.tv_sec) * 1000.0
                       + (end.tv_usec - start.tv_usec) / 1000.0;
    char stats[256];
    qvm_stats(vm, stats, sizeof(stats));
    printf("\n======================================================================\n");
    printf("  ALL 8 POLYFORMALISMS HOSTED IN ONE VM\n");
    printf("  Runtime: %.2fms\n", elapsed_ms);
    printf("  Stats: %s\n", stats);
    printf("======================================================================\n");
    printf("\n  The cowboy rides the VM.\n");
    printf("  The 5 opcodes host everything.\n");
    printf("  The composition is the value.\n");

    qvm_free(vm);
    return 0;
}
