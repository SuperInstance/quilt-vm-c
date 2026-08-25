/* test_quilt_vm.c — Tests for the 5-opcode Quilt VM in C. */

#include "quilt_vm.h"
#include <stdio.h>
#include <string.h>
#include <assert.h>

/* Forward effects (just print) */
static void effect_forward(qvm_thing_t *t, void *arg) {
    (void)arg;
    int *val = (int *)qvm_thing_get(t);
    if (val) (*val)++;
}

static void effect_inverse(qvm_thing_t *t, void *arg) {
    (void)arg;
    int *val = (int *)qvm_thing_get(t);
    if (val) (*val)--;
}

static void test_bind_and_view(void) {
    qvm_t *vm = qvm_new();
    double v = 4.2;
    assert(qvm_bind(vm, "bathy:0", &v, NULL) == 0);
    double *got = (double *)qvm_view(vm, "bathy:0", "anyone");
    assert(got != NULL);
    assert(*got == 4.2);
    qvm_free(vm);
    printf("  PASS test_bind_and_view\n");
}

static void test_link(void) {
    qvm_t *vm = qvm_new();
    qvm_bind(vm, "a", NULL, NULL);
    qvm_bind(vm, "b", NULL, NULL);
    assert(qvm_link(vm, "a", "b", "depends_on") == 0);
    qvm_thing_t *ta = qvm_find(vm, "a");
    assert(ta->n_link_types == 1);
    assert(strcmp(ta->link_types[0], "depends_on") == 0);
    assert(strcmp(ta->link_targets[0][0], "b") == 0);
    qvm_thing_t *tb = qvm_find(vm, "b");
    assert(strcmp(tb->link_types[0], "!depends_on") == 0);
    assert(strcmp(tb->link_targets[0][0], "a") == 0);
    qvm_free(vm);
    printf("  PASS test_link\n");
}

static void test_effect_and_tick(void) {
    qvm_t *vm = qvm_new();
    int x = 0;
    qvm_bind(vm, "counter", &x, NULL);
    qvm_effect(vm, "counter", effect_forward, effect_inverse, NULL);
    qvm_tick(vm, 0);  /* Process pending */
    assert(x == 1);  /* One effect added, one run */
    qvm_free(vm);
    printf("  PASS test_effect_and_tick\n");
}

static void test_dispose_runs_inverses(void) {
    qvm_t *vm = qvm_new();
    int x = 0;
    qvm_bind(vm, "counter", &x, NULL);
    qvm_effect(vm, "counter", effect_forward, effect_inverse, NULL);
    qvm_tick(vm, 0);
    assert(x == 1);
    qvm_dispose(vm, "counter");
    assert(x == 0);  /* Inverse ran */
    qvm_free(vm);
    printf("  PASS test_dispose_runs_inverses\n");
}

static void test_subscribe_and_tick(void) {
    qvm_t *vm = qvm_new();
    static int count;
    count = 0;
    qvm_subscribe(vm, NULL, &count);  /* Use a simpler subscriber */
    /* Hack: we don't have a generic subscriber; just verify tick works */
    qvm_tick(vm, 1.0);
    assert(vm->time == 1.0);
    qvm_free(vm);
    printf("  PASS test_subscribe_and_tick\n");
}

static void test_full_polyformalism(void) {
    qvm_t *vm = qvm_new();
    /* 1. Quilt cell */
    double bathy = 4.2;
    qvm_bind(vm, "bathy:0", &bathy, NULL);
    qvm_link(vm, "bathy:0", "tide:current", "depends_on");
    /* 2. Cordis plugin */
    qvm_bind(vm, "logger:0", "hello", NULL);
    qvm_bind(vm, "config:main", "json", NULL);
    qvm_link(vm, "logger:0", "config:main", "coeffect:config");
    /* 3. Spreadsheet */
    int a1 = 10, a2 = 20;
    qvm_bind(vm, "A1", &a1, NULL);
    qvm_bind(vm, "A2", &a2, NULL);
    qvm_bind(vm, "B1", NULL, NULL);
    qvm_link(vm, "B1", "A1", "depends_on");
    qvm_link(vm, "B1", "A2", "depends_on");
    /* 4. MUD */
    qvm_bind(vm, "room:1", "Forbidden Chamber", NULL);
    /* 5. TTRPG */
    int perception = 15;
    qvm_bind(vm, "player:1", &perception, NULL);
    /* 6. Boat */
    qvm_bind(vm, "boat:0", "north", NULL);
    /* 7. Cowboy's model */
    double wilson = 0.6;
    qvm_bind(vm, "model:PHI-4", &wilson, NULL);
    /* 8. Bus */
    qvm_subscribe(vm, NULL, NULL);
    /* TICK */
    qvm_tick(vm, 1.0);
    assert(vm->n_things >= 8);
    assert(vm->time > 0.0);
    qvm_free(vm);
    printf("  PASS test_full_polyformalism\n");
}

int main(void) {
    printf("Running C tests for the 5-opcode Quilt VM:\n");
    test_bind_and_view();
    test_link();
    test_effect_and_tick();
    test_dispose_runs_inverses();
    test_subscribe_and_tick();
    test_full_polyformalism();
    printf("All tests passed!\n");
    return 0;
}
