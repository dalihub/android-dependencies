#include <stdlib.h>

/* Called by DALi's JNI entry points before creating their first FcConfig.
 * Fontconfig 2.14 reads the environment and setenv copies its arguments. */
__attribute__((visibility("default"))) void
FcConfigPathInit (const char *path, const char *file)
{
    if (path && *path)
        setenv ("FONTCONFIG_PATH", path, 1);
    if (file && *file)
        setenv ("FONTCONFIG_FILE", file, 1);
}
