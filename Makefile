build: bcc.c
	gcc bcc.c -o bcc -g

clean: 
	rm bcc /usr/bin/bcc

install:
	cp bcc /usr/bin/bcc
