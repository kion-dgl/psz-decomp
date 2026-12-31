#ifndef PSZ_VALLEY_FIELD_H
#define PSZ_VALLEY_FIELD_H

/* One active field, separate from game memory. Units match exported stage
 * geometry. The adapter supplies local anchors and local floor triangles.
 * Directions are world N/E/S/W, rotations clockwise in quarter turns. */
int begin_field(int count);
int set_door(int i, int d, int j, int rotation, float x, float z);
int add_vertex(int i, int rotation, float x, float z);
/* edge = min(i,j)*20 + max(i,j), or -1 for uniform spacing. */
int assemble(float gap, int edge, int extra);
int overlaps(void);
float origin_x(int i);
float origin_z(int i);
/* For connected trees, count-1 spans, each [x,z,x2,z2,from,to]. */
float connector(int i, int index);
/* Returns the room owning the walkable point or -1 off the floor. */
int locate(float x, float z);
/* Test the centre and eight points around a small actor, allowing the
 * footprint to straddle room and connector boundaries. */
int footprint_room(float x, float z, float radius);
#endif
