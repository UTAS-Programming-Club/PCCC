#include "config.h"

#if defined __hasinclude
#	if __has_include (<sysexits.h>)
		#include <sysexits.h>
		const int cfg_notfound = EX_NOINPUT;
		const int cfg_fail = EX_DATAERR;
#	else
		const int cfg_notfound = 66;
		const int cfg_fail = 65;
#	endif
#else
		const int cfg_notfound = 66;
		const int cfg_fail = 65;
#endif

#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

#include "debug.h"

#define PATH_MAX 4096 /* a whole page */
/* unless you're apple */
/* or some other annoying architecture */

cfgfmt_t config = {
	.version_id = CFG_VERSION_MAX
};

const char file_name[] = "docgen.ini";

int get_config() {
	int cfg_fd = -1;
	{
		/* get config file */
		char *cwd = calloc(PATH_MAX + sizeof(file_name), 1);
		getcwd(cwd, PATH_MAX);


		free(cwd);
	}

	/* determine if cache exists */
	int cache_fd = open(".cache/parsed.bin", O_RDONLY);
	if (cache_fd > 0) {
		/* check version */
		uint32_t version;
		read(cache_fd, &version, sizeof(version));

		if (version < CFG_VERSION_MAX) {
			dbg_print("Cache is old, ignoring...");
		} else {
			/* if so, is the cfg file newer? */


			// TODO: validate that reading will work even if it's invalid
			// evil pointer maths
			read(cache_fd,
				(char*)&config + sizeof(uint32_t),
				sizeof(config) - sizeof(uint32_t));
		}
	}
	close(cache_fd);

	return 0;
}
