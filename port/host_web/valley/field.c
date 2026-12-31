#include "field.h"
/* Allocation-free assembly for the port. All coordinates use local export
 * units, +Z south. Read the 52-byte records through an adapter, never in place. */
#define MAX_ROOMS 20
#define MAX_TRI 64

typedef struct {
    float x, z;
} Point;
typedef struct {
    Point door[4], floor[MAX_TRI * 3], origin;
    int link[4], count;
} Room;
typedef struct {
    Point a, b;
    int from, to;
} Span;
static Room room[MAX_ROOMS];
static Span span[MAX_ROOMS * 2];
static int n, spans;

static Point rotate(Point p, int turns) {
    while (turns-- > 0)
        p = (Point){-p.z, p.x};
    return p;
}
static Point add(Point p, Point q) { return (Point){p.x + q.x, p.z + q.z}; }
static Point sub(Point p, Point q) { return (Point){p.x - q.x, p.z - q.z}; }

int begin_field(int count) {
    n = count >= 2 && count <= MAX_ROOMS ? count : 0;
    spans = 0;
    for (int i = 0; i < n; i++) {
        room[i].count = 0;
        for (int d = 0; d < 4; d++)
            room[i].link[d] = -1;
    }
    return n;
}
int set_door(int i, int d, int j, int rotation, float x, float z) {
    if ((unsigned)i >= (unsigned)n || (unsigned)d >= 4 || (unsigned)rotation >= 4 ||
        (unsigned)j >= (unsigned)n || i == j)
        return 0;
    room[i].link[d] = j;
    room[i].door[d] = rotate((Point){x, z}, rotation);
    return 1;
}
int add_vertex(int i, int rotation, float x, float z) {
    if ((unsigned)i >= (unsigned)n || (unsigned)rotation >= 4 || room[i].count >= MAX_TRI * 3)
        return 0;
    room[i].floor[room[i].count++] = rotate((Point){x, z}, rotation);
    return 1;
}
int assemble(float gap, int edge, int extra) {
    int queue[MAX_ROOMS] = {0}, used = 1, mask = 1;
    spans = 0;
    if (!n || !(gap >= 1 && gap <= 48) || extra < 0 || gap + extra > 48)
        return 0;
    room[0].origin = (Point){0, 0};
    for (int k = 0; k < used; k++) {
        int i = queue[k];
        if (!room[i].count || room[i].count % 3)
            return 0;
        for (int d = 0; d < 4; d++) {
            int j = room[i].link[d];
            if (j < 0)
                continue;
            if (room[j].link[d ^ 2] != i)
                return 0;
            Point a = add(room[i].origin, room[i].door[d]);
            // An undirected link is identified by its ordered pair of room indices.
            int key = i < j ? i * MAX_ROOMS + j : j * MAX_ROOMS + i;
            float length = gap + (edge == key ? extra : 0);
            Point b = add(a, rotate((Point){0, -length}, d));
            Point origin = sub(b, room[j].door[d ^ 2]);
            if (mask & (1 << j)) {
                Point e = sub(origin, room[j].origin);
                if (e.x * e.x + e.z * e.z > .00001f)
                    return 0;
                continue;
            }
            mask |= 1 << j;
            queue[used++] = j;
            room[j].origin = origin;
            span[spans++] = (Span){a, b, i, j};
        }
    }
    return used == n;
}
float origin_x(int i) { return (unsigned)i < (unsigned)n ? room[i].origin.x : 0; }
float origin_z(int i) { return (unsigned)i < (unsigned)n ? room[i].origin.z : 0; }
float connector(int i, int index) {
    if ((unsigned)i >= (unsigned)spans)
        return -1;
    Span s = span[i];
    switch (index) {
    case 0:
        return s.a.x;
    case 1:
        return s.a.z;
    case 2:
        return s.b.x;
    case 3:
        return s.b.z;
    case 4:
        return s.from;
    default:
        return s.to;
    }
}
static float cross(Point a, Point b) { return a.x * b.z - a.z * b.x; }
int locate(float x, float z) {
    Point p = {x, z};
    for (int i = 0; i < n; i++) {
        Point q = sub(p, room[i].origin);
        if (q.x < -28.01f || q.x > 28.01f || q.z < -28.01f || q.z > 28.01f)
            continue;
        for (int k = 0; k + 2 < room[i].count; k += 3) {
            Point *t = room[i].floor + k;
            Point a = sub(t[0], q), b = sub(t[1], q), c = sub(t[2], q);
            float u = cross(a, b), v = cross(b, c), w = cross(c, a);
            if ((u >= -.0001f && v >= -.0001f && w >= -.0001f) ||
                (u <= .0001f && v <= .0001f && w <= .0001f))
                return i;
        }
    }
    for (int i = 0; i < spans; i++) {
        Span s = span[i];
        Point d = sub(s.b, s.a), q = sub(p, s.a);
        float len = d.x * d.x + d.z * d.z, t = q.x * d.x + q.z * d.z, side = cross(d, q);
        if (t >= 0 && t <= len && side * side <= 9 * len)
            return t < len * .5f ? s.from : s.to;
    }
    return -1;
}

int footprint_room(float x, float z, float radius) {
    int owner = locate(x, z);
    if (owner < 0 || !(radius >= 0))
        return -1;
    float d = radius * 0.70710678f;
    for (int side = -1; side <= 1; side += 2) {
        if (locate(x + side * radius, z) < 0 || locate(x, z + side * radius) < 0 ||
            locate(x + side * d, z + d) < 0 || locate(x + side * d, z - d) < 0)
            return -1;
    }
    return owner;
}

/* Positive-area intersection, allowing a shared edge. Used for snapshots
 * which have not passed the offline seed sweep. */
static int separated(const Point *a, const Point *b) {
    for (int i = 0; i < 3; i++) {
        Point edge = sub(a[(i + 1) % 3], a[i]);
        float sign = cross(edge, sub(a[(i + 2) % 3], a[i])) < 0 ? -1 : 1;
        int outside = 1;
        for (int j = 0; j < 3; j++)
            if (sign * cross(edge, sub(b[j], a[i])) > .0001f)
                outside = 0;
        if (outside)
            return 1;
    }
    return 0;
}
static int triangle(int part, int t, Point *p) {
    if (part < n) {
        Room *r = &room[part];
        if (3 * t >= r->count)
            return 0;
        for (int k = 0; k < 3; k++)
            p[k] = add(r->origin, r->floor[3 * t + k]);
    } else {
        if (t >= 2)
            return 0;
        Span s = span[part - n];
        Point side = s.a.x == s.b.x ? (Point){3, 0} : (Point){0, 3};
        p[0] = add(s.a, side);
        p[1] = t ? add(s.b, side) : sub(s.a, side);
        p[2] = sub(s.b, side);
    }
    return 1;
}
int overlaps(void) {
    Point a[3], b[3];
    for (int i = 0; i < n + spans; i++)
        for (int j = 0; j < i; j++)
            for (int ta = 0; triangle(i, ta, a); ta++)
                for (int tb = 0; triangle(j, tb, b); tb++)
                    if (!separated(a, b) && !separated(b, a))
                        return 1;
    return 0;
}
