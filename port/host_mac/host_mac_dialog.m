#import <AppKit/AppKit.h>
#import <Foundation/Foundation.h>
#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>
#include "host_mac_dialog.h"
#include <string.h>

static void ensure_app_ready(void) {
    NSApplication *app = [NSApplication sharedApplication];
    if ([app activationPolicy] == NSApplicationActivationPolicyProhibited) {
        [app setActivationPolicy:NSApplicationActivationPolicyRegular];
    }
    [app activateIgnoringOtherApps:YES];
}

int psz_mac_pick_rom_dialog(char *out_path, size_t out_cap) {
    if (!out_path || out_cap == 0) return 0;
    out_path[0] = '\0';
    @autoreleasepool {
        ensure_app_ready();
        NSOpenPanel *panel = [NSOpenPanel openPanel];
        [panel setTitle:@"Phantasy Star Zero — First-Time Setup"];
        [panel setMessage:@"Select your legally obtained Phantasy Star 0 (USA) Nintendo DS ROM (.nds).\n"
                          @"It will be verified and saved in your app data folder so future launches boot directly."];
        [panel setPrompt:@"Select ROM"];
        [panel setCanChooseFiles:YES];
        [panel setCanChooseDirectories:NO];
        [panel setAllowsMultipleSelection:NO];
        UTType *ndsType = [UTType typeWithFilenameExtension:@"nds"];
        if (ndsType) {
            [panel setAllowedContentTypes:@[ ndsType ]];
        }
        NSModalResponse resp = [panel runModal];
        if (resp == NSModalResponseOK && [panel URL] != nil) {
            const char *fsPath = [[[panel URL] path] UTF8String];
            if (fsPath && fsPath[0] != '\0') {
                strncpy(out_path, fsPath, out_cap - 1);
                out_path[out_cap - 1] = '\0';
                return 1;
            }
        }
    }
    return 0;
}

void psz_mac_alert_error(const char *title, const char *message) {
    @autoreleasepool {
        ensure_app_ready();
        NSAlert *alert = [[NSAlert alloc] init];
        [alert setAlertStyle:NSAlertStyleWarning];
        [alert setMessageText:title ? [NSString stringWithUTF8String:title] : @"Phantasy Star Zero"];
        [alert setInformativeText:message ? [NSString stringWithUTF8String:message] : @""];
        [alert addButtonWithTitle:@"OK"];
        [alert runModal];
    }
}

int psz_mac_alert_retry(const char *title, const char *message) {
    @autoreleasepool {
        ensure_app_ready();
        NSAlert *alert = [[NSAlert alloc] init];
        [alert setAlertStyle:NSAlertStyleWarning];
        [alert setMessageText:title ? [NSString stringWithUTF8String:title] : @"Invalid ROM"];
        [alert setInformativeText:message ? [NSString stringWithUTF8String:message] : @""];
        [alert addButtonWithTitle:@"Choose Another ROM"];
        [alert addButtonWithTitle:@"Quit"];
        NSModalResponse resp = [alert runModal];
        return (resp == NSAlertFirstButtonReturn) ? 1 : 0;
    }
}

uint32_t *psz_mac_load_png_argb(const char *path, int *out_w, int *out_h) {
    if (out_w) *out_w = 0;
    if (out_h) *out_h = 0;
    if (!path || !path[0]) return NULL;
    @autoreleasepool {
        NSString *nsPath = [NSString stringWithUTF8String:path];
        if (!nsPath) return NULL;
        NSData *data = [NSData dataWithContentsOfFile:nsPath];
        if (!data) return NULL;
        NSBitmapImageRep *rep = [NSBitmapImageRep imageRepWithData:data];
        if (!rep) return NULL;
        NSInteger w = [rep pixelsWide];
        NSInteger h = [rep pixelsHigh];
        if (w <= 0 || h <= 0 || w > 4096 || h > 4096) return NULL;

        CGImageRef cg = [rep CGImage];
        if (!cg) return NULL;
        uint8_t *rgba = (uint8_t *)calloc((size_t)w * (size_t)h, 4u);
        if (!rgba) return NULL;

        CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
        CGContextRef ctx = CGBitmapContextCreate(
            rgba, (size_t)w, (size_t)h, 8, (size_t)w * 4u, cs,
            (CGBitmapInfo)(kCGImageAlphaPremultipliedLast | kCGBitmapByteOrder32Big));
        CGColorSpaceRelease(cs);
        if (!ctx) { free(rgba); return NULL; }
        CGContextDrawImage(ctx, CGRectMake(0, 0, (CGFloat)w, (CGFloat)h), cg);
        CGContextRelease(ctx);

        uint32_t *argb = (uint32_t *)malloc((size_t)w * (size_t)h * sizeof(uint32_t));
        if (!argb) { free(rgba); return NULL; }
        size_t n = (size_t)w * (size_t)h;
        for (size_t i = 0; i < n; i++) {
            uint32_t r = rgba[i * 4 + 0];
            uint32_t g = rgba[i * 4 + 1];
            uint32_t b = rgba[i * 4 + 2];
            uint32_t a = rgba[i * 4 + 3];
            if (a > 0u && a < 255u) {
                r = (r * 255u + a / 2u) / a; if (r > 255u) r = 255u;
                g = (g * 255u + a / 2u) / a; if (g > 255u) g = 255u;
                b = (b * 255u + a / 2u) / a; if (b > 255u) b = 255u;
            }
            argb[i] = (a << 24) | (r << 16) | (g << 8) | b;
        }
        free(rgba);
        if (out_w) *out_w = (int)w;
        if (out_h) *out_h = (int)h;
        return argb;
    }
}
