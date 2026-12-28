#define _GNU_SOURCE

#include <stdio.h>
#include <dlfcn.h>
#include <X11/Xlib.h>
#include <X11/XKBlib.h>

typedef XkbDescPtr (*XkbGetKeyboardFunc)(
    Display *,
    unsigned int,
    unsigned int
);

XkbDescPtr XkbGetKeyboard(
    Display *display,
    unsigned int which,
    unsigned int device_spec)
{
    static XkbGetKeyboardFunc real_function = NULL;

    if (real_function == NULL) {
        real_function = (XkbGetKeyboardFunc)
            dlsym(RTLD_NEXT, "XkbGetKeyboard");

        if (real_function == NULL) {
            fprintf(stderr,
                    "[xkb-fallback] Could not resolve real XkbGetKeyboard: %s\n",
                    dlerror());
            return NULL;
        }
    }

    /* First try the original implementation. */
    XkbDescPtr result = real_function(
        display,
        which,
        device_spec
    );

    if (result != NULL) {
        fprintf(stderr,
                "[xkb-fallback] Original XkbGetKeyboard succeeded "
                "(device %u)\n",
                device_spec);
        return result;
    }

    fprintf(stderr,
            "[xkb-fallback] Original XkbGetKeyboard failed "
            "(device %u); attempting fallback\n",
            device_spec);

    /*
     * Retrieve the client and server keyboard maps.
     */
    XkbDescPtr fallback = XkbGetMap(
        display,
        XkbAllClientInfoMask | XkbAllServerInfoMask,
        device_spec
    );

    if (fallback == NULL) {
        fprintf(stderr,
                "[xkb-fallback] XkbGetMap failed (device %u)\n",
                device_spec);
        return NULL;
    }

    /*
     * Retrieve keyboard names.
     */
    Status status = XkbGetNames(
        display,
        XkbAllNamesMask,
        fallback
    );

    if (status != Success) {
        fprintf(stderr,
                "[xkb-fallback] XkbGetNames failed (device %u)\n",
                device_spec);

        XkbFreeKeyboard(fallback, XkbAllComponentsMask, True);
        return NULL;
    }

    fprintf(stderr,
            "[xkb-fallback] Fallback succeeded (device %u)\n",
            device_spec);

    return fallback;
}

