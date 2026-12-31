/* Operate on world coordinates before GX near clipping. The room matrices
 * include their NSBMD scale and rotation. mtx_proj includes the camera. */
static int arca_dx, arca_dz, arca_b, arca_drawn;
static float arca_distance, link_side;
static int link_area;
static float stair_base;
static void arca_begin(int link) {
    arca_dx = link ? ((link >> 1) & 3) - 1 : 0;
    arca_dz = link ? ((link >> 3) & 3) - 1 : 0;
    unsigned shape = link ? link_shape() : 0;
    link_area = shape & 255;
    link_side = (int8_t)(shape >> 8) * .25f;
    arca_b = link & 32;
    arca_distance = (link >> 6) / 256.f;
    stair_base = (shape >> (arca_distance < 42 ? 16 : 24)) & 255;
}

static void arca_vertex(GxVert *v, float x, float y, float z) {
    if (arca_refresh) {
        arca_begin(arca_current());
        arca_refresh = 0;
    }
    if (!(arca_dx || arca_dz)) {
        v->side = v->along = v->height = 0;
        return;
    }
    const float *m = g_gx.mtx_pos;
    float wx = x * m[0] + y * m[4] + z * m[8] + m[12];
    float wz = x * m[2] + y * m[6] + z * m[10] + m[14];
    v->along = wx * arca_dx + wz * arca_dz;
    v->side = wx * arca_dz - wz * arca_dx - link_side;
    v->height = x * m[1] + y * m[5] + z * m[9] + m[13];
}

static GxVert arca_point(float a, float s, float y, unsigned rgb) {
    const float *m = g_gx.mtx_proj;
    s += link_side;
    float x = a * arca_dx + s * arca_dz, z = a * arca_dz - s * arca_dx;
    GxVert v = {0};
    v.x = x * m[0] + y * m[4] + z * m[8] + m[12];
    v.y = x * m[1] + y * m[5] + z * m[9] + m[13];
    v.z = x * m[2] + y * m[6] + z * m[10] + m[14];
    v.w = x * m[3] + y * m[7] + z * m[11] + m[15];
    v.r = (rgb >> 16) / 255.f;
    v.g = ((rgb >> 8) & 255) / 255.f;
    v.b = (rgb & 255) / 255.f;
    return v;
}

/* Extrude one section of the passage along its axis. */
static void arca_strip(const uint8_t *ram, float a, float b, float s, float y, float t, float h,
                       unsigned c, unsigned d) {
    GxVert p = arca_point(a, s, y, c), q = arca_point(a, t, h, d);
    GxVert r = arca_point(b, t, h, d), v = arca_point(b, s, y, c);
    gx_submit_raw(ram, &p, &q, &r);
    gx_submit_raw(ram, &p, &r, &v);
}
/* Arca A's floor is built from three longitudinal strips, with the
 * hedge starting at +/-3. Different room variants end at 37.5 or 45.
 * Meet at the bisector instead of laying a second deck over either one. */
static int arca_extend_walk(const uint8_t *ram, const GxVert *a, const GxVert *b, const GxVert *c) {
    GxVert v[] = {*a, *b, *c};
    int end = 0, inside = 0;
    for (int i = 0; i < 3; i++) {
        float s = fabsf(v[i].side), y = v[i].height;
        if (s > 6.01f || (y != 0 && (fabsf(y - 1.5f) > .01f || s < 3.7f || s > 4.3f)))
            return 0;
        if (fabsf(v[i].along - 42.f) <= 7.f)
            end++;
        else if (fabsf(v[i].along - 42.f) > 17.f)
            inside++;
    }
    if (!end || end + inside != 3 || !inside)
        return 0;
    const float *m = g_gx.mtx_proj;
    for (int i = 0; i < 3; i++) {
        float delta = 42.f - v[i].along;
        if (fabsf(delta) > 7.f)
            continue;
        float x = delta * arca_dx, z = delta * arca_dz;
        v[i].x += x * m[0] + z * m[8];
        v[i].y += x * m[1] + z * m[9];
        v[i].z += x * m[2] + z * m[10];
        v[i].w += x * m[3] + z * m[11];
    }
    gx_submit_raw(ram, v, v + 1, v + 2);
    return 1;
}

/* While the original entrance material is bound, wrap its pilasters
 * along the passage. Preserve the palette and the material's lighting. */
static void arca_gallery(const uint8_t *ram, float center, const GxVert *face) {
    const float span = (42.f - center) / 2;
    for (int side = -1; side <= 1; side += 2) {
        for (int i = 0; i < 2; i++) {
            float start = center + i * span, finish = start + span;
            float s = side * 4.6f;
            GxVert p = arca_point(start, s, 0, 0), q = arca_point(finish, s, 0, 0);
            GxVert r = arca_point(finish, s, 6, 0), t = arca_point(start, s, 6, 0);
            p.u = t.u = i ? 108 : 65;
            q.u = r.u = i ? 65 : 108;
            p.v = q.v = 127.9375f;
            r.v = t.v = 71.f;
            p.r = q.r = face->r;
            p.g = q.g = face->g;
            p.b = q.b = face->b;
            r.r = t.r = .98f;
            r.g = t.g = .94f;
            r.b = t.b = 1.f;
            gx_submit_raw(ram, &p, &q, &r);
            gx_submit_raw(ram, &p, &r, &t);
        }
    }
}

static void arca_bridge(const uint8_t *ram) {
    uint32_t attr = g_gx.poly_attr, tex = g_gx.teximage_param;
    g_gx.poly_attr = (31u << 16) | 0xc0;
    g_gx.teximage_param = 0;
    if (!arca_b) {
        for (int k = -1; k <= 1; k += 2) {
            arca_strip(ram, 36, 48, k * 4.63f, -.1f, k * 4.63f, 6, 0x422e4d, 0x957487);
            arca_strip(ram, 36, 48, k * 4.59f, 5.3f, k * 2.8f, 6, 0xf7d88e, 0x593149);
        }
        arca_strip(ram, 36, 48, -2.8f, 6, 2.8f, 6, 0x593149, 0x593149);
        arca_strip(ram, 41.86f, 42.14f, -3, .012f, 3, .012f, 0x725645, 0x806041);
        arca_strip(ram, 41.92f, 42.08f, -3, .018f, 3, .018f, 0xd5af6b, 0xffebbb);
        g_gx.poly_attr = attr;
        g_gx.teximage_param = tex;
        return;
    }
    unsigned trim = 0x62f2c6, light = 0xff84ce;
    /* The camera near plane extends beyond the player's collision radius.
     * Recess wall panels so it clears the jamb at either edge of the walk. */
    for (int i = 0; i < 8; i++) {
        float a = 36 + i * 1.5f, b = a + 1.5f;
        unsigned deck = 0x544763;
        arca_strip(ram, a, b, -4.6f, .005f, 4.6f, .005f, 0x53435b, 0x53435b);
        arca_strip(ram, a + .035f, b - .035f, -4.6f, .01f, 4.6f, .01f, deck, deck + 0x151017);
        for (int k = -1; k <= 1; k += 2) {
            arca_strip(ram, a, b, k * .94f, .02f, k * 1.02f, .02f, trim, light);
            arca_strip(ram, a, b, k * 3.08f, .02f, k * 4.6f, .02f, trim, 0x604765);
            arca_strip(ram, a, b, k * 4.6f, 0, k * 4.6f, 6, 0x211a36, 0x736087);
            arca_strip(ram, a, b, k * 4.56f, .32f, k * 4.56f, .42f, light, trim);
            arca_strip(ram, a, b, k * 4.56f, 4.4f, k * 4.56f, 4.65f, trim, light);
            arca_strip(ram, a + .06f, b - .06f, k * 4.58f, .7f, k * 4.58f, 4.2f, 0x483855, 0x967a92);
            arca_strip(ram, a + .14f, b - .14f, k * 4.55f, 1.4f, k * 4.55f, 1.49f, trim, light);
            arca_strip(ram, a, b, k * 3.35f, .02f, k * 4.6f, .68f, 0x322842, 0x806880);
            arca_strip(ram, a, b, k * 3.34f, .025f, k * 3.44f, .08f, light, trim);
            arca_strip(ram, a + .22f, b - .22f, k * 4.54f, 1.8f, k * 4.54f, 3.9f, 0x2f2944, 0x655372);
            arca_strip(ram, a + .25f, b - .25f, k * 4.53f, 3.78f, k * 4.53f, 3.87f, trim, light);
            arca_strip(ram, a, b, k * 4.6f, 5, k * 2, 6, 0x3c324f, 0x735974);
        }
        arca_strip(ram, a, b, -2, 6, 2, 6, 0x302645, 0x584264);
    }
    /* Close the bevels and frame both openings with a solid threshold. */
    for (int end = 0; end < 2; end++) {
        float a = end ? 48.f : 36.f;
        for (int k = -1; k <= 1; k += 2) {
            GxVert p = arca_point(a, k * 3.35f, 0, 0x483957);
            GxVert q = arca_point(a, k * 4.6f, 0, 0x362743);
            GxVert r = arca_point(a, k * 4.6f, .7f, trim);
            gx_submit_raw(ram, &p, &q, &r);
            p = arca_point(a, k * 4.6f, 5, trim);
            q = arca_point(a, k * 4.6f, 6, 0x261b37);
            r = arca_point(a, k * 2, 6, 0x483957);
            gx_submit_raw(ram, &p, &q, &r);
        }
        arca_strip(ram, a - .085f, a + .085f, -3.4f, .024f, 3.4f, .024f, light, trim);
    }
    g_gx.poly_attr = attr;
    g_gx.teximage_param = tex;
}

/* Split the textured wall at the jambs. Slide the middle portion up,
 * keeping the original UVs, and clip it at the lintel. */
static int arca_split(const GxVert *in, int n, GxVert *out, float sign, float limit, int vertical) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        const GxVert *p = in + i, *q = in + ((i + 1) % n);
        float a = sign * (vertical ? p->height : p->side) - limit;
        float b = sign * (vertical ? q->height : q->side) - limit;
        if (a <= 0)
            out[count++] = *p;
        if ((a < 0 && b > 0) || (a > 0 && b < 0))
            out[count++] = gx_lerp_vert(p, q, a / (a - b));
    }
    return count;
}
static void arca_fan(const uint8_t *ram, GxVert *v, int n) {
    for (int i = 2; i < n; i++)
        gx_submit_raw(ram, v, v + i - 1, v + i);
}

/* Both sets have a raised landing. Move the terrain origin down by the
 * rise under the player so the character and follow camera ride the ramp
 * together without changing the game's flat combat coordinates. */
static float landing_rise(void) {
    float run = 42.f - fabsf(arca_distance - 42.f);
    float start = link_area == 4 ? stair_base : 30.46f;
    float t = (run - start) / (42.f - start);
    return (t < 0 ? 0 : t > 1 ? 1 : t) * (link_area == 4 ? 1.6f : 1.5f);
}
static void raise_vertex(GxVert *v, float dy) {
    v->x += dy * g_gx.mtx_proj[4];
    v->y += dy * g_gx.mtx_proj[5];
    v->z += dy * g_gx.mtx_proj[6];
    v->w += dy * g_gx.mtx_proj[7];
}

static void landing_bridge(const uint8_t *ram) {
    if (link_area == 4)
        return;
    uint32_t attr = g_gx.poly_attr, tex = g_gx.teximage_param;
    g_gx.poly_attr = (31u << 16) | 0xc0;
    g_gx.teximage_param = 0;
    float y = 1.5f - landing_rise();
    unsigned stone = arca_b ? 0xb39881 : 0x292536;
    unsigned accent = arca_b ? 0x7beaf8 : 0xc04667;
    for (int k = -1; k <= 1; k += 2) {
        arca_strip(ram, 39.9f, 44.1f, k * 3, y - .45f, k * 3, y + .28f, 0x231e23, stone);
        arca_strip(ram, 39.9f, 44.1f, k * 3, y + .28f, k * 3.42f, y + .28f, accent, stone);
        arca_strip(ram, 39.9f, 44.1f, k * 3.48f, y - .45f, k * 3.48f, y + 8, stone, 0x211926);
        arca_strip(ram, 39.9f, 44.1f, k * 3.46f, y + 4.6f, k * 3.46f, y + 4.7f, stone, accent);
    }
    arca_strip(ram, 39.9f, 44.1f, -3.5f, y + 7.6f, 3.5f, y + 7.6f, stone, stone);
    g_gx.poly_attr = attr;
    g_gx.teximage_param = tex;
}

static void landing_triangle(const uint8_t *ram, const GxVert *a, const GxVert *b, const GxVert *c) {
    GxVert v[] = {*a, *b, *c}, clip[5];
    float center = (a->along + b->along + c->along) / 3;
    float travel = (22 - fabsf(arca_distance - 42)) / 10.f;
    if (travel > 1)
        travel = 1;
    if (travel < 0)
        travel = 0;
    float lift = 0;
    if (fabsf(center - 42) < 2.6f && a->height > 1.3f && b->height > 1.3f && c->height > 1.3f &&
        (a->height > 8 || b->height > 8 || c->height > 8) && fabsf(a->side) < 3.5f &&
        fabsf(b->side) < 3.5f && fabsf(c->side) < 3.5f)
        lift = 8 * travel * travel * (3 - 2 * travel);
    const float *m = g_gx.mtx_proj;
    const float *model = g_gx.mtx_pos;
    int far = model[12] * arca_dx + model[14] * arca_dz > 42;
    float rise = landing_rise();
    for (int i = 0; i < 3; i++) {
        GxVert *p = &v[i];
        float gap = 42 - p->along;
        /* Keep the UVs of the native stairs. Extend the upper lip of each
         * staircase to the common plane, including the side trim. */
        if (fabsf(gap) < 2.6f && fabsf(p->side) < 3.5f && p->height < 1.8f && p->height > -.1f) {
            float x = gap * arca_dx, z = gap * arca_dz;
            p->x += x * m[0] + z * m[8];
            p->y += x * m[1] + z * m[9];
            p->z += x * m[2] + z * m[10];
            p->w += x * m[3] + z * m[11];
            p->along = 42;
        }
        raise_vertex(p, lift - rise);
    }
    /* Each room owns the space up to its landing, including its backdrop.
     * Split crossing faces instead of dropping the entire cliff or sky. */
    int n = 0;
    for (int i = 0; i < 3; i++) {
        GxVert *p = v + i, *q = v + (i + 1) % 3;
        float u = (far ? 1 : -1) * (p->along - 42), w = (far ? 1 : -1) * (q->along - 42);
        if (u >= 0)
            clip[n++] = *p;
        if ((u > 0 && w < 0) || (u < 0 && w > 0))
            clip[n++] = gx_lerp_vert(p, q, u / (u - w));
    }
    arca_fan(ram, clip, n);
}

static void gx_submit_tri(const uint8_t *ram, const GxVert *a, const GxVert *b, const GxVert *c) {
    /* The exit beacon is a billboard on the local 27-unit ring. Hide
     * only the one for the physical opening, including on the return trip. */
    const float *m = g_gx.mtx_pos;
    if ((arca_dx || arca_dz) && m[5] == 1.f && m[13] > 1.f && m[13] < 3.f &&
        fabsf(m[12] * arca_dx + m[14] * arca_dz - 27.f) < .01f &&
        fabsf(m[12] * arca_dz - m[14] * arca_dx - link_side) < .4f)
        return;
    if ((arca_dx || arca_dz) && g_gx.mtx_pos[5] >= 4.f && g_gx.mtx_proj[15] != 1.f) {
        if (!arca_drawn) {
            arca_drawn = 1;
            if (link_area == 4 || link_area == 7)
                landing_bridge(ram);
            else
                arca_bridge(ram);
        }
        if (link_area == 4 || link_area == 7) {
            landing_triangle(ram, a, b, c);
            return;
        }
        float center = (a->along + b->along + c->along) / 3.f;
        if (!arca_b) {
            if (arca_extend_walk(ram, a, b, c))
                return;
            if (fabsf(fabsf(center - 42.f) - 5.f) < .6f && fabsf(fabsf(a->side) - 5.25f) < .01f &&
                fabsf(fabsf(b->side) - 5.25f) < .01f && fabsf(fabsf(c->side) - 5.25f) < .01f &&
                (a->height == 0) + (b->height == 0) + (c->height == 0) == 2 &&
                (a->height > 12 || b->height > 12 || c->height > 12))
                arca_gallery(ram, center, a);
        }
        float lift = (15.f - fabsf(arca_distance - center)) * .85f;
        /* Open both ends of the gallery together. Otherwise the player
         * looks straight into the untextured back of the far shutter. */
        if (!arca_b) {
            float travel = (20.f - fabsf(arca_distance - 42.f)) / 10.f;
            if (travel > 1.f)
                travel = 1.f;
            lift = travel > 0 ? 6.f * travel * travel * (3.f - 2.f * travel) : 0;
        }
        if (lift > 0 && center > 35 && center < 49 && fabsf(a->along - center) < 1 &&
            fabsf(b->along - center) < 1 && fabsf(c->along - center) < 1 &&
            (a->height > 0 || b->height > 0 || c->height > 0) &&
            (a->height < 6 || b->height < 6 || c->height < 6)) {
            if (lift > 6)
                lift = 6;
            GxVert tri[] = {*a, *b, *c}, p[10], q[10];
            int n = arca_split(tri, 3, p, 1, -4.6f, 0);
            arca_fan(ram, p, n);
            n = arca_split(tri, 3, p, -1, -4.6f, 0);
            arca_fan(ram, p, n);
            n = arca_split(tri, 3, p, 1, 4.6f, 0);
            n = arca_split(p, n, q, -1, 4.6f, 0);
            int top = arca_split(q, n, p, -1, -6, 1);
            arca_fan(ram, p, top);
            n = arca_split(q, n, p, 1, 6 - lift, 1);
            for (int i = 0; i < n; i++) {
                p[i].x += lift * g_gx.mtx_proj[4];
                p[i].y += lift * g_gx.mtx_proj[5];
                p[i].z += lift * g_gx.mtx_proj[6];
                p[i].w += lift * g_gx.mtx_proj[7];
            }
            arca_fan(ram, p, n);
            return;
        }
    }
    gx_submit_raw(ram, a, b, c);
}
