#include "args.h"

int main(const int argv,
         const char *const argc[const static argv + 1]) {

	/* note that each function descends, check docs for the function tree */
	return parse_args(argv, argc);
}
