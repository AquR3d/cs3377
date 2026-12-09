#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
	puts(getenv(argv[1]));

	// type this into consol
	// x=5
	// echo $x
	// export x
	//
	// ... export makes x an environment/global variable
	// y=10
	// expr $x + $y
}
