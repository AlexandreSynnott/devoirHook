#include <stdio.h>
#include <stdarg.h>
#include <unistd.h>
#include <dlfcn.h>

int printf(const char *format, ...){

	const char msg[] = "[HOOK] printf intercepter\n";
	write(2, msg, sizeof(msg)-1);

	static int (*real_vprintf)(const char *, va_list) = NULL;
	if (!real_vprintf){
		real_vprintf = (int (*)(const char *, va_list)) dlsym (RTLD_NEXT, "vprintf");
		if (!real_vprintf){
			const char err[] = "[HOOK] pas marcher\n";
			write(2, err, sizeof(err)-1);
			return -1;
		}
	}
	va_list ap;
	va_start(ap, format);
	int r = real_vprintf(format, ap);
	va_end(ap);
	return r;
}
