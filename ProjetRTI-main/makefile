.SILENT:
all : RTIserveur RTIclient

RTIserveur:	RTIserveur.c util.o tcplib.o
		echo creation de RTIserveur
		cc RTIserveur.c -o RTIserveur -pthread util.o tcplib.o

RTIclient:	RTIclient.c util.o tcplib.o
		echo creation de RTIclient
		cc RTIclient.c -o RTIclient util.o tcplib.o

util.o:	util.h	util.c tcplib.o
		echo creation de util.o
		cc -c util.c tcplib.o
	
tcplib.o: tcplib.h tcplib.c
		echo creation de tcplib.o
		cc -c tcplib.c

clean: 
	rm *.o
