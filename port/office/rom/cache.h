/* Desktop story cache. No source tree, credentials, child processes or network. */
#include "psz_story_base.h"
#include "archive.h"
#include "texture.h"
#include "joints.h"
#include "model.h"
#include "actors.h"
#include "stages.h"
#include "market.h"
#include "base.h"

static int story_rom_read(void *context,const char *name,const uint8_t **bytes,size_t *size) {
    struct w2c_env *env=context;
    int id=nds_fnt_find_file_id(env,name);
    uint32_t off,len;
    if (id<0 || !rom_fid_bounds(env,(uint32_t)id,&off,&len)) return 0;
    *bytes=env->rom_buf+off;
    *size=len;
    return 1;
}

static int story_generate(StoryBake *b) {
    if (setjmp(b->abort_build)) return 0;
    sb_build(b,(StoryData){b,story_base_data,sizeof story_base_data});
    return 1;
}

/* Fast local cache identity, including modified dumps with the same game ID. */
static uint64_t story_cache_id(const uint8_t *p,size_t n) {
    uint64_t h=STORY_BASE_REV ^ (uint64_t)n;
    while (n>=8) {
        uint64_t word;
        memcpy(&word,p,8);
        h=(h^word)*UINT64_C(1099511628211);
        p+=8;n-=8;
    }
    while (n--) h=(h^*p++)*UINT64_C(1099511628211);
    return h;
}

static void story_cache(OfficeScene *scene,struct w2c_env *env) {
    Uint64 start=SDL_GetPerformanceCounter();
    if (env->rom_size<0x50 || memcmp(env->rom_buf+12,"C24E",4) ||
        (uint64_t)env->fnt_off+env->fnt_sz>env->rom_size ||
        (uint64_t)env->fat_off+env->fat_sz>env->rom_size) return;
    uint64_t key=story_cache_id(env->rom_buf,env->rom_size);
    char path[1200],tmp[1240];
    int n=snprintf(path,sizeof path,"%s/story-%016llx.bin",env->data_dir,(unsigned long long)key);
    if (n<0 || (size_t)n>=sizeof path) return;
    int hit=office_load(scene,path);
    if (!hit) {
        fprintf(stderr,"[story] Building local scenes from ROM...\n");
        StoryBake b={.read=story_rom_read,.context=env};
#ifdef _WIN32
        snprintf(tmp,sizeof tmp,"%s.%lu.tmp",path,GetCurrentProcessId());
        wchar_t output[1240],final[1200];
        if (!MultiByteToWideChar(CP_UTF8,0,tmp,-1,output,SDL_arraysize(output)) ||
            !MultiByteToWideChar(CP_UTF8,0,path,-1,final,SDL_arraysize(final))) return;
        b.out=_wfopen(output,L"wb");
#else
        snprintf(tmp,sizeof tmp,"%s.XXXXXX",path);
        int fd=mkstemp(tmp);
        if (fd>=0) {
            b.out=fdopen(fd,"wb");
            if (!b.out) { close(fd); psz_unlink(tmp); }
        }
#endif
        if (!b.out) {
            fprintf(stderr,"[story] Cannot create cache in %s. Continuing with standard dialogue.\n",env->data_dir);
            return;
        }
        b.arena=malloc(STORY_WORK_BYTES);
        int ok=b.arena && story_generate(&b);
        if (fclose(b.out)) ok=0;
        free(b.arena);
        /* Validate before publishing. office_load keeps the costume stream open. */
        if (!ok || !office_load(scene,tmp)) {
#ifdef _WIN32
            DeleteFileW(output);
#else
            psz_unlink(tmp);
#endif
            fprintf(stderr,"[story] Cannot build scene cache. Continuing with standard dialogue.\n");
            return;
        }
#ifdef _WIN32
        SDL_RWclose(scene->looks);
        scene->looks=NULL;
        int saved=MoveFileExW(output,final,MOVEFILE_REPLACE_EXISTING);
        if (!saved) DeleteFileW(output);
        if (!saved || !(scene->looks=SDL_RWFromFile(path,"rb"))) {
            office_free(scene);
            fprintf(stderr,"[story] Cannot reopen scene cache at %s\n",path);
            return;
        }
#else
        if (rename(tmp,path)!=0) {
            psz_unlink(tmp);
            fprintf(stderr,"[story] Cannot save scene cache to %s\n",path);
            return;
        }
#endif
    }
    double elapsed=(SDL_GetPerformanceCounter()-start)/(double)SDL_GetPerformanceFrequency();
    fprintf(stderr,"[story] %s %s in %.3f s\n",hit ? "Loaded":"Built",path,elapsed);
}
