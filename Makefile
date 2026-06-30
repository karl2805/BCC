OBJS = Lexer.o Parser.o Tacky.o AssAST.o preamble.o helpers.o 
FLAGS = -Wall -Wextra -Wpedantic -g

build: bcc.c $(OBJS)
	gcc $(FLAGS) bcc.c $(OBJS) -o bcc -g
	rm *.o

Lexer.o: Lexer.c
	gcc $(FLAGS) -c Lexer.c

Parser.o: Parser.c
	gcc $(FLAGS) -c Parser.c 

Tacky.o: Tacky.c
	gcc $(FLAGS) -c Tacky.c

AssAST.o: AssAST.c
	gcc $(FLAGS) -c AssAST.c

preamble.o: preamble.c
	gcc $(FLAGS) -c preamble.c

helpers.o: helpers.c
	gcc $(FLAGS) -c helpers.c

clean: 
	rm bcc $(OBJS) /usr/bin/bcc

install:
	cp bcc /usr/bin/bcc
