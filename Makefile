CC = cc

CFLAGS = -Wall -Wextra -g

TARGET = my_Preprocessor

OBJS = main.o \
       preprocessor.o \
       comments.o \
       headers.o \
       macros.o

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

main.o: main.c preprocessor.h
	$(CC) $(CFLAGS) -c main.c

preprocessor.o: preprocessor.c preprocessor.h comments.h headers.h macros.h
	$(CC) $(CFLAGS) -c preprocessor.c

comments.o: comments.c comments.h
	$(CC) $(CFLAGS) -c comments.c

headers.o: headers.c headers.h
	$(CC) $(CFLAGS) -c headers.c

macros.o: macros.c macros.h
	$(CC) $(CFLAGS) -c macros.c

clean:
	rm -f *.o $(TARGET) *.i temp_comments.c temp_headers.c
