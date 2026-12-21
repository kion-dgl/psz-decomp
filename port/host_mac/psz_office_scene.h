/* Optional, local-only pack produced by port/office/bake.mjs.
 * Software perspective rasterizer for desktop SDL. Cache the stationary set
 * and its depth buffer between camera moves; only actors animate each frame. */
#ifndef PSZ_OFFICE_SCENE_H
#define PSZ_OFFICE_SCENE_H
#include <SDL.h>
#include <stdint.h>
#include <math.h>
#include <string.h>

enum { MARKET_RESIDENTS=72, MARKET_HUMAR, MARKET_LIGHT, MARKET_MAG,
       GUILD_ENTRY=MARKET_MAG+5, FIELD_FIRST, FIELD_LIMIT=96 };
enum { MOTION_IDLE, MOTION_ACTION, MOTION_FALL, MOTION_RISE,
       MOTION_RUN, MOTION_LEAN, MOTION_CAST, MOTION_THROW, MOTION_RECOIL,
       MOTION_READY, MOTION_BALANCE, MOTION_KICK, MOTION_KNEEL, MOTION_REACH,
       MOTION_LIFT, MOTION_CARRY, MOTION_WAVE, MOTION_RIDE,
       MOTION_PUNCH, MOTION_AID, MOTION_CALL, MOTION_SUPPORT, MOTION_MOURN,
       MOTION_FLOWERS, MOTION_SIGNAL };
/* Virtual views of the same CAST mesh, cut at its neck joint. */
enum { OGI_HEAD=-1, OGI_BODY=-2 };

typedef struct {
    uint32_t id, n, count, idle, action, w, h;
    float neck[3];
    const uint32_t *tex, *indices, *rgb;
    const float *uv, *xyz, *grip;
} OfficeMesh;
typedef struct { float x,y,z,u,v,r,g,b; } OfficeVertex;
typedef struct { float x,y,z,tilt,zoom,pan; } OfficeCamera;
typedef struct {
    void *pack;
    SDL_RWops *looks;
    Sint64 looks_offset;
    int look;
    uint32_t *hunter;
    OfficeMesh meshes[1280];
    int count, w, h;
    OfficeVertex *vertices;
    OfficeCamera cam, market;
    float nod_pitch, head_yaw, head_roll, dye_limit;
    int has_residents, field_count, has_story_motion, has_snow_motion, has_field_motion, has_reply_motion;
    int dragon, tentacle, hildegao; /* optional animated meshes following the field rooms */
    const uint32_t *fields; /* background number and side quest mask per room */
    SDL_Texture *texture, *font;
    const uint32_t *advance, *atlas;
    int room;
    uint32_t *pixels, *background;
    float *depth, *static_depth;
} OfficeScene;

static void office_free(OfficeScene *s) {
    if (s->texture) SDL_DestroyTexture(s->texture);
    if (s->font) SDL_DestroyTexture(s->font);
    if (s->looks) SDL_RWclose(s->looks);
    SDL_free(s->hunter);
    SDL_free(s->pack);
    SDL_free(s->vertices);
    SDL_free(s->pixels);
    SDL_free(s->depth);
    memset(s, 0, sizeof(*s));
}

static int office_load(OfficeScene *s, const char *path) {
    SDL_RWops *file = SDL_RWFromFile(path,"rb");
    if (!file) return 0;
    Sint64 bytes = SDL_RWsize(file) - 14*4*45*128*128*2;
    if (bytes < 28 || bytes > 164*1024*1024 || bytes%4) { SDL_RWclose(file); return 0; }
    s->looks=file;
    s->looks_offset=bytes;
    s->look=-1;
    s->hunter=SDL_malloc(128*128*sizeof(uint32_t));
    s->pack=SDL_malloc((size_t)bytes);
    if (!s->pack || !s->hunter) goto fail;
    size_t len=SDL_RWread(file,s->pack,1,(size_t)bytes);
    const uint32_t *p = s->pack, *end = p + len/4;
    if (len != (size_t)bytes || memcmp(p,"PSZO",4) || p[1]<5 || p[1]>13 ||
        p[2]>SDL_arraysize(s->meshes)) goto fail;
    uint32_t version=p[1];
    s->count = (int)p[2];
    p += 3;
    s->has_story_motion=version>=8;
    s->has_snow_motion=version>=9;
    s->has_field_motion=version>=10;
    s->has_reply_motion=version>=11;
    if (version>=7) {
        if (!*p || *p>FIELD_LIMIT) goto fail;
        s->field_count=(int)*p++;
        if (end-p<2*s->field_count+4) goto fail;
        s->fields=p;
        for (int i=0;i<s->field_count;i++,p+=2) {
            if (p[0]<8 || p[0]>55 || (p[1]&~0xfffeu)) goto fail;
            for (int j=0;j<i;j++) {
                const uint32_t *prev=s->fields+2*j;
                if (prev[0]==p[0] && ((prev[1]&p[1]) || !(prev[1]|p[1]))) goto fail;
            }
        }
    } else if (version==6) {
        static const uint32_t valley[]={8,0};
        s->fields=valley;
        s->field_count=1;
    }
    /* Camera and level coordinates come from the same stage bake. */
    float view[4];
    memcpy(view,p,sizeof(view));
    p+=4;
    if (!(view[0]>0 && view[0]<10 && view[1]>4.5f && view[1]<12 &&
          fabsf(view[2])<1 && view[3]>.5f && view[3]<3)) goto fail;
    s->market=(OfficeCamera){0,view[0],view[1],view[2],view[3],.5f};
    if (end-p < 96+768*288) goto fail;
    s->advance=p; p+=96;
    s->atlas=p; p+=768*288;
    for (int i=0;i<95;i++) if (!s->advance[i] || s->advance[i]>48) goto fail;
    uint32_t max_n=0;
    int mesh_limit=FIELD_FIRST+s->field_count;
    if (version>=12) {
        s->dragon=mesh_limit++;
        s->tentacle=mesh_limit++;
    }
    if (version>=13) {
        s->hildegao=mesh_limit;
        mesh_limit+=3; /* idle, walk, challenge */
    }
    uint8_t seen[FIELD_FIRST+FIELD_LIMIT+5]={0};
    for (int k=0;k<s->count;k++) {
        if (end-p < 10) goto fail;
        OfficeMesh *m=&s->meshes[k];
        m->id=p[0]; m->n=p[1]; m->count=p[2]; m->idle=p[3]; m->action=p[4]; m->w=p[5]; m->h=p[6];
        memcpy(m->neck,p+7,sizeof(m->neck));
        for (int j=0;j<3;j++) if (!(fabsf(m->neck[j])<4)) goto fail;
        p += 10;
        if (m->id>=(uint32_t)mesh_limit || !m->n || m->n>200000 || !m->count || m->count>1000000 || m->count%3 ||
            !m->idle || m->idle>64 || m->action>160 || !m->w || !m->h || m->w>512 || m->h>512) goto fail;
        if (version>=12 && m->id>=(uint32_t)s->dragon && (m->idle!=32 || m->action)) goto fail;
        int player=(m->id>=2 && m->id<=15) || (m->id>=30 && m->id<MARKET_RESIDENTS);
        if ((player || m->id==MARKET_HUMAR) && (m->w!=128 || m->h!=128)) goto fail;
        if (version>=13 && ((m->id==22 && m->action!=48) || (m->id==23 && m->action!=32))) goto fail;
        if (s->has_reply_motion) {
            if ((player && m->action!=(m->id==5 || m->id==11 || (version>=13 && m->id==8)?160:144)) ||
                (m->id==16 && m->action!=128) || (m->id==17 && m->action!=160)) goto fail;
        } else if (s->has_field_motion) {
            if ((player && m->action!=(m->id==5 || m->id==11 || (version>=13 && m->id==8)?96:80)) ||
                (m->id==16 && m->action!=112) || (m->id==17 && m->action!=144)) goto fail;
        } else if (s->has_story_motion && ((player && m->action!=(version>=9?64:48)) ||
                   (m->id==17 && m->action!=(version>=9?80:64)))) goto fail;
        uint32_t coords = m->n*3*(m->idle+m->action);
        if (end-p < m->w*m->h + m->count + m->n*3 + coords) goto fail;
        m->tex=p; p+=m->w*m->h;
        m->indices=p; p+=m->count;
        m->uv=(const float *)p; p+=m->n*2;
        m->rgb=p; p+=m->n;
        m->xyz=(const float *)p; p+=coords;
        if ((s->has_snow_motion && (player || m->id==17)) || (version>=13 && m->id==22)) {
            if (end-p<16*3) goto fail;
            m->grip=(const float *)p; p+=16*3;
            for (int i=0;i<16*3;i++) if (!(fabsf(m->grip[i])<4)) goto fail;
        }
        for (uint32_t i=0;i<m->count;i++) if (m->indices[i]>=m->n) goto fail;
        for (uint32_t i=0;i<coords;i++) if (!(fabsf(m->xyz[i])<256)) goto fail;
        for (uint32_t i=0;i<2*m->n;i++) if (!(fabsf(m->uv[i])<100)) goto fail;
        if (m->n>max_n) max_n=m->n;
        seen[m->id]=1;
    }
    if (p!=end || memchr(seen,0,MARKET_RESIDENTS) ||
        memchr(seen+GUILD_ENTRY,0,mesh_limit-GUILD_ENTRY)) goto fail;
    s->has_residents=seen[MARKET_RESIDENTS];
    for (int i=MARKET_RESIDENTS;i<GUILD_ENTRY;i++)
        if (seen[i]!=s->has_residents) goto fail;
    s->vertices=SDL_malloc(max_n*sizeof(OfficeVertex));
    if (s->vertices) return 1;
fail:
    office_free(s);
    return 0;
}

static int office_field_room(const OfficeScene *s, int background, int side) {
    int room=0;
    for (int i=0;i<s->field_count;i++) {
        if (s->fields[2*i]!=(uint32_t)background) continue;
        uint32_t mask=s->fields[2*i+1];
        if (!mask) room=FIELD_FIRST+i;
        else if (side>0 && side<=15 && (mask&(1u<<side))) return FIELD_FIRST+i;
    }
    return room;
}

static OfficeVertex office_project(const OfficeScene *s, float x,float y,float z) {
    const OfficeCamera *c=&s->cam;
    float dz=c->z-z, dy=y-c->y, cs=cosf(c->tilt), sn=sinf(c->tilt);
    float depth=dz*cs-dy*sn;
    if (depth<.12f) return (OfficeVertex){0};
    float f=s->h*c->zoom/depth;
    return (OfficeVertex){s->w*c->pan+(x-c->x)*f,s->h*.5f-(dz*sn+dy*cs)*f,1/depth};
}

static void office_triangle(OfficeScene *s, const OfficeMesh *m, OfficeVertex a, OfficeVertex b, OfficeVertex c) {
    if (!a.z || !b.z || !c.z) return;
    int x0=(int)fmaxf(0,fminf(a.x,fminf(b.x,c.x)));
    int x1=(int)fminf(s->w-1,fmaxf(a.x,fmaxf(b.x,c.x)));
    int y0=(int)fmaxf(0,fminf(a.y,fminf(b.y,c.y)));
    int y1=(int)fminf(s->h-1,fmaxf(a.y,fmaxf(b.y,c.y)));
    if (x1<x0 || y1<y0) return;
    float bx=b.x-a.x, by=b.y-a.y, cx=c.x-a.x, cy=c.y-a.y;
    float det=bx*cy-by*cx;
    if (fabsf(det)<.0001f) return;
    bx/=det; by/=det; cx/=det; cy/=det;
    for (int y=y0;y<=y1;y++) {
        for (int x=x0;x<=x1;x++) {
            float dx=x+.5f-a.x, dy=y+.5f-a.y;
            float j=dx*cy-dy*cx, k=dy*bx-dx*by, i=1-j-k;
            if (i<-.00001f || j<-.00001f || k<-.00001f) continue;
            int dest=y*s->w+x;
            float z=i*a.z+j*b.z+k*c.z;
            if (z<=s->depth[dest]) continue;
            uint32_t r=255,g=255,bl=255,alpha=255;
            if (m->w>1 || m->h>1) {
                float u=(a.u*i+b.u*j+c.u*k)/z, v=(a.v*i+b.v*j+c.v*k)/z;
                int tx=(int)((u-floorf(u))*m->w)%m->w, ty=(int)((v-floorf(v))*m->h)%m->h;
                uint32_t pixel=m->tex[ty*m->w+tx]; /* RGBA8 */
                alpha=pixel>>24;
                if (alpha<(m->id==MARKET_LIGHT?1:128)) continue;
                r=pixel&255; g=(pixel>>8)&255; bl=(pixel>>16)&255;
                if (m->id==1 && y<s->dye_limit && r<118 && bl<112) {
                    g=SDL_min(245u,102+g*2);
                    r=r/2+13; bl=bl/2+21;
                }
            }
            if (m->id==19 || m->id==MARKET_LIGHT || m->id>=FIELD_FIRST) {
                /* GX interpolates vertex lighting in perspective, like UVs. */
                i*=a.z/z; j*=b.z/z; k*=c.z/z;
            }
            r=(uint32_t)(r*(a.r*i+b.r*j+c.r*k));
            g=(uint32_t)(g*(a.g*i+b.g*j+c.g*k));
            bl=(uint32_t)(bl*(a.b*i+b.b*j+c.b*k));
            if (m->id==MARKET_LIGHT) {
                /* Translucent market lighting never occludes actors. */
                uint32_t dst=s->pixels[dest], inv=255-alpha;
                r=(r*alpha+((dst>>16)&255)*inv)/255;
                g=(g*alpha+((dst>>8)&255)*inv)/255;
                bl=(bl*alpha+(dst&255)*inv)/255;
            } else s->depth[dest]=z;
            s->pixels[dest]=0xff000000u|(r<<16)|(g<<8)|bl;
        }
    }
}

/* A directed scene can layer a pose on the interpolated clip, in model
 * space. The first idle sample provides a stable reference for each vertex. */
typedef void (*OfficePoseFn)(const void *,const float *,float *,float *,float *);
static void office_draw_posed(OfficeScene *s, int id, float x,float y,float z,
                              float angle, int action, float cycle, const uint32_t *skin,
                              OfficePoseFn pose, const void *context) {
    int detached=id==OGI_HEAD || id==OGI_BODY, head=id==OGI_HEAD;
    if (detached) {
        id=22;
        if (head) y-=1.59f;
    }
    float cs=cosf(angle), sn=sinf(angle);
    /* The sampled hunter already faces Kai. Other models face local +Z.
     * Rotate the weighted head vertices around the idle neck pivot. */
    int gesture=skin && !action && (s->nod_pitch || s->head_yaw || s->head_roll);
    float pitch=s->nod_pitch;
    float fx=id==MARKET_HUMAR?.894427f:0, fz=id==MARKET_HUMAR?-.447214f:1;
    float dcos=cosf(pitch)-1, dsin=sinf(pitch);
    float yc=cosf(s->head_yaw)-1, ys=sinf(s->head_yaw);
    float rc=cosf(s->head_roll)-1, rs=sinf(s->head_roll);
    for (int k=0;k<s->count;k++) {
        const OfficeMesh *m=&s->meshes[k];
        if (m->id!=(uint32_t)id) continue;
        OfficeMesh variant;
        if (skin) {
            variant=*m;
            variant.tex=skin;
            m=&variant;
        }
        uint32_t start=action && m->action ? m->idle : 0;
        uint32_t len=start ? m->action : m->idle;
        /* The first 16 action frames remain the walk in every pack.
         * Extra clips end on a held pose, except for the running loop. */
        if (start && s->has_story_motion) {
            /* Clip order after walk differs for Sarisa and the hunters.
             * Kai has the hunter layout with a run in place of the toss. */
            static const int clips[]={-1,0,1,2,1,2,3,3,4,4,5,6,7,8,5,6,5,5,6,7,8,7,9,1,2};
            if ((unsigned)action>=SDL_arraysize(clips)) continue;
            int clip=clips[action];
            if (action==MOTION_RUN) {
                if (id==16) clip=3;
                else if (id!=17) clip=s->has_reply_motion && id<MARKET_RESIDENTS &&
                    ((id>=2 && id<=15) || id>=30)?5:0;
            }
            if (s->hildegao && id==23 && action==MOTION_RUN) clip=1;
            if (id==8 && action==MOTION_SIGNAL) clip=9;
            if (s->has_reply_motion && (action==MOTION_RIDE || action==MOTION_WAVE)) clip=9;
            /* Older packs still show the closest equivalent for a
             * newly directed action. Never drop a speaker for a clip. */
            if (!s->has_reply_motion && action>=MOTION_PUNCH) {
                if (action==MOTION_MOURN) clip=7;
                else if (action==MOTION_SUPPORT) clip=6;
                else clip=4;
            }
            if (clip<0 || (clip+1)*16>(int)len) continue;
            start+=clip*16;
            len=16;
        }
        int once=action>MOTION_ACTION && action!=MOTION_RUN;
        float t=once?SDL_clamp(cycle,0.f,1.f)*(len-1):(cycle-floorf(cycle))*len;
        uint32_t frame=(uint32_t)t%len;
        const float *p=m->xyz+(start+frame)*m->n*3;
        const float *q=m->xyz+(start+(frame+1)%len)*m->n*3;
        float f=t-floorf(t);
        for (uint32_t i=0;i<m->n;i++,p+=3,q+=3) {
            float px=p[0]+(q[0]-p[0])*f, py=p[1]+(q[1]-p[1])*f, pz=p[2]+(q[2]-p[2])*f;
            if (pose) pose(context,m->xyz+3*i,&px,&py,&pz);
            uint32_t rgb=m->rgb[i];
            if (gesture && (rgb>>24)) {
                float weight=(rgb>>24)/255.f;
                float dx=px-m->neck[0], up=py-m->neck[1], dz=pz-m->neck[2];
                float forward=dx*fx+dz*fz, side=dx*fz-dz*fx;
                /* Each reply moves about one axis. */
                float df=forward*(dcos+yc)+up*dsin-side*ys;
                float ds=side*(yc+rc)+forward*ys-up*rs;
                py+=weight*(up*(dcos+rc)-forward*dsin+side*rs);
                px+=weight*(fx*df+fz*ds);
                pz+=weight*(fz*df-fx*ds);
            }
            OfficeVertex v=office_project(s,x+cs*px+sn*pz,y+py,z+cs*pz-sn*px);
            v.u=m->uv[2*i]*v.z;
            v.v=m->uv[2*i+1]*v.z;
            v.r=((rgb>>16)&255)/255.f; v.g=((rgb>>8)&255)/255.f; v.b=(rgb&255)/255.f;
            s->vertices[i]=v;
        }
        for (uint32_t i=0;i<m->count;i+=3) {
            const uint32_t *idx=m->indices+i;
            if (detached) {
                unsigned weight=(m->rgb[idx[0]]>>24)+(m->rgb[idx[1]]>>24)+(m->rgb[idx[2]]>>24);
                if ((weight>=383)!=head) continue;
            }
            office_triangle(s,m,s->vertices[idx[0]],s->vertices[idx[1]],s->vertices[idx[2]]);
        }
    }
}

static void office_draw_skinned(OfficeScene *s,int id,float x,float y,float z,
                                float angle,int action,float cycle,const uint32_t *skin) {
    office_draw_posed(s,id,x,y,z,angle,action,cycle,skin,NULL,NULL);
}

static void office_draw_mesh(OfficeScene *s,int id,float x,float y,float z,
                             float angle,int action,float cycle) {
    office_draw_skinned(s,id,x,y,z,angle,action,cycle,NULL);
}

static int office_begin(OfficeScene *s, SDL_Renderer *r, SDL_Rect vp, OfficeCamera camera, int room) {
    if (!s->pack || vp.h<1 || vp.w<1) return 0;
    int h=room==19 || room>=GUILD_ENTRY?384:432;
    int w=(int)fminf(1080, roundf(h*(float)vp.w/vp.h));
    if (w<1) return 0;
    size_t bytes=(size_t)w*h*4;
    if (!s->font) {
        s->font=SDL_CreateTexture(r,SDL_PIXELFORMAT_RGBA32,SDL_TEXTUREACCESS_STATIC,768,288);
        if (!s->font) return 0;
        SDL_UpdateTexture(s->font,NULL,s->atlas,768*4);
        SDL_SetTextureBlendMode(s->font,SDL_BLENDMODE_BLEND);
        SDL_SetTextureScaleMode(s->font,SDL_ScaleModeLinear);
    }
    if (s->w!=w || s->h!=h) {
        if (s->texture) SDL_DestroyTexture(s->texture);
        SDL_free(s->pixels);
        SDL_free(s->depth);
        s->w=s->h=0;
        s->texture=SDL_CreateTexture(r,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STREAMING,w,h);
        s->pixels=SDL_malloc(bytes*2);
        s->depth=SDL_malloc(bytes*2);
        if (!s->texture || !s->pixels || !s->depth) return 0;
        SDL_SetTextureBlendMode(s->texture,SDL_BLENDMODE_BLEND);
        SDL_SetTextureScaleMode(s->texture,SDL_ScaleModeNearest);
        s->w=w; s->h=h;
        s->background=s->pixels+w*h;
        s->static_depth=s->depth+w*h;
        s->cam.zoom=0;
    }
    if (s->room!=room || memcmp(&camera,&s->cam,sizeof(camera))) {
        s->room=room;
        s->cam=camera;
        memset(s->depth,0,bytes);
        uint32_t clear=room==19?0xff99cde6:room==20 || room==GUILD_ENTRY?0xff2f4659:0xffdfc698;
        for (int i=0;i<w*h;i++) s->pixels[i]=clear;
        if (room) office_draw_mesh(s,room==1?0:room,0,0,0,0,0,0);
        if (room==19 && s->has_residents) office_draw_mesh(s,MARKET_LIGHT,0,0,0,0,0,0);
        memcpy(s->background,s->pixels,bytes);
        memcpy(s->static_depth,s->depth,bytes);
    } else {
        memcpy(s->pixels,s->background,bytes);
        memcpy(s->depth,s->static_depth,bytes);
    }
    return 1;
}
#endif
