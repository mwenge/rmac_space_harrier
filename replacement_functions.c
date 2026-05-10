#if defined(WIN32) || defined(WIN64)

// Microsoft™ Windows™ dependent code

// There is one, and only one case where this is needed and that's in a Visual
// Studio™ environment.  Even building a Windows™ executable with MXE doesn't
// require this.  So, even though this kind of thing is POSIX, it can't be
// included in a Visual Studio™ environment without adding a 3rd party shim.
// So we've made our own shim.
//
// The shim is minimal because the code in RMAC that uses it is minimal.  If it
// gets expanded in the future for some reason, the shim will have to expand
// too.  :-/  But that will never happen, right?  ;-)
//

#include "replacement_functions.h"

#define VC_EXTRALEAN
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

static DIR dummy;

DIR * opendir(const char * name)
{
	BOOL test = ((GetFileAttributesA(name) & FILE_ATTRIBUTE_DIRECTORY) != INVALID_FILE_ATTRIBUTES);

	return (test ? &dummy : NULL);
}

int closedir(DIR * dir)
{
	return 0;
}

#endif

// Since strdup() is being deprecated we might as well have a drop-in replacement here.
// I am not really sure how to handle this since every compiler in any system has their
// own preference. Also, it appears that the strdup family of functions was re-added
// in the c23 standard (not prepared to face the mess in the codebase that this change
// will bring). So we'll leave it like this for now and see how it goes...

#include <stdlib.h>
#include <string.h>

#if !defined(_MSC_VER) && !defined(_ATARI_ST_)
char *strdup(const char *str)
{
	if (!str) return 0;

	int len = strlen(str) + 1;
	char *buf = malloc(len);

	if (buf)
    {
		memset(buf, 0, len);
		memcpy(buf, str, len - 1);
    }
	return buf;
}
#endif
