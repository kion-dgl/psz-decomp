#include "field.h"
#include <assert.h>

int main(void) {
    /* Two south-facing local exits. Rotate the destination to face north. */
    const float strip[][2] = {{-3, 20}, {3, 20}, {3, 28}, {3, 28}, {-3, 28}, {-3, 20}};
    assert(!begin_field(21));
    assert(begin_field(2) == 2);
    for (int i = 0; i < 2; i++)
        for (int v = 0; v < 6; v++)
            assert(add_vertex(i, 2 * i, strip[v][0], strip[v][1]));
    assert(set_door(0, 2, 1, 0, 0, 28));
    assert(!assemble(8, -1, 0));
    assert(set_door(1, 0, 0, 2, 0, 28));
    assert(assemble(8, -1, 0));
    assert(!overlaps());
    assert(origin_z(1) == 64 && connector(0, 3) == 36);
    assert(locate(0, 27) == 0 && locate(0, 31) == 0 && locate(0, 32) == 1 && locate(0, 37) == 1);
    assert(locate(3.1f, 32) == -1);
    assert(footprint_room(2.4f, 28, .5f) == 0);
    assert(footprint_room(2.4f, 32, .5f) == 1);
    assert(footprint_room(2.6f, 32, .5f) == -1);
    assert(footprint_room(0, 20, .5f) == -1);
    assert(footprint_room(0, 32, -.5f) == -1);
    assert(assemble(8, 1, 6) && origin_z(1) == 70);
    assert(locate(0, 40) == 1 && !overlaps());
    return 0;
}
