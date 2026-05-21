CC       = gcc
TMLIBDIR = /home/campus13/jmayo/public/ravel/linux-x86_64/lib/
TMINCLUDEDIR = /home/campus13/jmayo/public/ravel/include/
CFLAGS = -Wall -Wextra -O2 -g -std=c11 -D_GNU_SOURCE -fno-pie -I$(TMINCLUDEDIR)
OBJ_FILE = thread-main.o thread.o boat-monitor.o
EXE_FILE = prog5
LDFLAGS += -L$(TMLIBDIR) -no-pie
LDLIBS += -lravel -lpthread -ldl

${EXE_FILE}: ${OBJ_FILE} thread.h boat-monitor.h
	${CC} ${FLAGS}  -o ${EXE_FILE}  ${OBJ_FILE} ${LDFLAGS} ${LDLIBS}

thread-main.o: thread-main.c
	${CC} ${DFLAGS} ${IFLAGS} ${CFLAGS} -c thread-main.c

thread.o: thread.c
	${CC} ${DFLAGS} ${IFLAGS} ${CFLAGS} -c thread.c

boat-monitor.o: boat-monitor.c
	${CC} ${DFLAGS} ${IFLAGS} ${CFLAGS} -c boat-monitor.c

clean:
	rm -f ${OBJ_FILE} ${EXE_FILE}
