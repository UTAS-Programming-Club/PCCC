#ifndef CONFIG_H
#define CONFIG_H

/** @page Config

<p>
Config is stored in <code>docgen.ini</code>, and mostly conforms to the .ini
format expected by Microsoft.
</p>

*/

#include <stdint.h>

#define CFG_VERSION_MAX 0

typedef struct ConfigFormat {
	uint32_t version_id; /* if we overflow, something has gone really wrong */
} cfgfmt_t;
extern cfgfmt_t config;

/**
@brief Config parser + handler.
Handles collecting and parsing the <code>docgen.ini</code> file as neccessary.
File must exist, docgen comes with no defaults.
@updated 2026-12-12
*/
int get_config();

#endif
