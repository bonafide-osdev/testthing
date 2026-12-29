//              ---- main.c ----
// this source code (making up part of the libthing test)
// is copyright 2008 Scott Parlane, ALL RIGHTS RESERVED
// this code is covered by the BGL (BFOS Global License)

#include "stdio.h"
#include "string.h"
#include "sys/os.h"
#include "extra/diag.h"
#include "auth/auth.h"
#include "con/con.h"
#include "thing/thing.h"

#define TURN 250 // (ms)

// A console, as a thing
static thing *make(const char *name){
	con *c = con_create(name, (size_2d){ 80, 24 });
	return (c == NULL) ? NULL : con_to_thing(c);
}

static bool print(const thing *t, const char *text){
	return thing_write_s(t, text, strlen(text));
}

int main(void){
	set_description("TESTTHING");
	if(!auth_init_connect() || !auth_become_user("scott", "scottspass")){
		printf("TESTTHING: couldn't log in\n");
		return 1;
	}
	thing *mything = make("thing");
	thing *closed = make("closed thing");
	if(mything == NULL || closed == NULL){
		printf("TESTTHING: couldn't create the consoles\n");
		return 1;
	}
	bool ok = print(closed, "Nobody should see this\n") && thing_close(closed);
	ok = ok && print(mything, "This is a console, as a thing\n");
	ok = ok && thing_write_b(mything, "(at a place)", 12, (size_2d){ 60, 20 });
	__libc_set_default_output(mything);
	printf("And this is from printf\n");
	__libc_set_default_output(NULL);
	printf("TESTTHING: %s\n", ok ? "has written to its thing" : "couldn't write to its thing");
	for(unsigned i = 0; ok && thread_sleep(TURN); i++){
		char text[64];
		snprintf(text, sizeof(text), "%u ", i);
		ok = print(mything, text);
		size_t length = thing_read_s(mything, text, sizeof(text) - 1);
		text[length] = '\0';
		if(length > 0){
			printf("TESTTHING: read '%s'\n", text);
		}
	}
	printf("TESTTHING: can't %s\n", ok ? "sleep" : "print");
	return 1;
}
