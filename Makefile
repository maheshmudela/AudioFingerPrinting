# Define required macros here
SHELL = /bin/sh

HOME=/home/mahesh/FINGERPRINT/APPLICATION/
OBJS =  FPDbCreate_app.o 

OBJSEARCH = search_app.o
OBJTEST = test.o
MPEG_OBJS = mpegts_dash.o

FPANALYSIS_OBJS = FPAnalaysis.o FPAnalysis_test.o 

STREAM_OBJS=streaming_mfcc.o

CFLAGS = -Wall -g  -fPIC -DDEBUGGING_ENABLED
CC = gcc
CXX = g++  -std=c++11  --verbose -Wc++0x-compat
#g++ -c -g -I$(INCLUDE) -Wall -Wextra -pedantic-errors -fPIC -ltag kwt_upd_meta.cpp
#// INSTALL-FFMPEG/include/
#-shared -I$(INCLUDE) -Wl,-soname,libkw_taglib.so 
#INCLUDES= -I$(HOME)/../essentia/src/   -I$(HOME)/../essentia/src/essentia/   -I$(HOME)/../essentia/src/essentia/streaming/ -I$(HOME)/../essentia/src/essentia/streaming/algorithms/  -I$(HOME)/../essentia/test/3rdparty/gtest-1.6.0/include/   -I$(HOME)/../essentia/test/src/basetest/ -I$(HOME)/../ffmpeg/INSTALL-FFMPEG/include/

#LIBS =  -L/home/tuff-gamer/MAHESH_MUDELA/essentia/build/src  -L$(HOME)/../ffmpeg/INSTALL-FFMPEG/lib/ -lm -lessentia  -lavformat -lavdevice -lavfilter -lavutil -lavcodec  -lpthread

INCLUDES= -I$(HOME)  -I/usr/include/eigen3/  -I$(HOME)/../essentia/src/   -I$(HOME)/../essentia/src/essentia/   -I$(HOME)/../essentia/src/essentia/streaming/ -I$(HOME)/../essentia/src/essentia/streaming/algorithms/  -I$(HOME)/../essentia/test/3rdparty/gtest-1.6.0/include/   -I$(HOME)/../essentia/test/src/basetest/ -I$(HOME)/../essentia/include -I$(HOME)/../essentia/src/examples/ -I$(HOME)/../essentia/src/examples/outdated/

LIBS =  -L$(HOME)/../essentia/build/src  -L$(HOME)/../essentia/lib  -lm -lessentia  -lavformat -lavutil -lavcodec -lavresample -lpthread

all: FPAnalysis_test FPDbCreate_app

#mpegts_dash:${MPEG_OBJS}
#	${CXX} ${CFLAGS} ${INCLUDES} -o $@ ${MPEG_OBJS} ${LIBS}

#search_app:${OBJSEARCH}
#	${CXX} ${CFLAGS} ${INCLUDES} -o $@ ${OBJSEARCH} ${LIBS}

#test:${OBJTEST}
#	${CXX} ${CFLAGS} ${INCLUDES} -o $@ ${OBJTEST} ${LIBS}

FPAnalysis_test:${FPANALYSIS_OBJS}
	${CXX} ${CFLAGS} ${INCLUDES} -o $@ ${FPANALYSIS_OBJS} ${LIBS}


#streaming_mfcc:${STREAM_OBJS}
#	${CXX} ${CFLAGS} ${INCLUDES} -o $@ ${STREAM_OBJS} ${LIBS}


install:
	cp  FPAnalysis_test ${HOME}/SETUP-BFA 
	cp  FPDbCreate_app ${HOME}/SETUP-BFA

FPDbCreate_app:${OBJS}
	${CXX} ${CFLAGS} ${INCLUDES} -o $@ ${OBJS} ${LIBS}

clean:
	-rm -f *.o core *.core FPAnalysis_test FPDbCreate_app

.cpp.o:
	${CXX} ${CFLAGS} ${INCLUDES} -c $<
