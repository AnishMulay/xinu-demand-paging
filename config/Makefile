#
# Make the Xinu configuration program
#
CC	?= cc
LEX	?= flex
YACC	?= bison -y     # Flag enables yacc-compatible filenames
DEFS	=
CFLAGS	= -std=gnu89 -Wno-error=implicit-function-declaration -Wno-deprecated-non-prototype ${DEFS}
LFLAGS	=

all:		config

config:		lex.yy.c y.tab.c
		${CC} ${CFLAGS} -o config y.tab.c ${LFLAGS}

lex.yy.c:	config.l
		${LEX} config.l

y.tab.c:	config.y
		${YACC} config.y

clean:
		/bin/rm -f lex.yy.c y.tab.c core
