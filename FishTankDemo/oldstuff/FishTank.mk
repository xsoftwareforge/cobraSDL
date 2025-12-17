

BASE_INC= -I/usr/local/include  -I../engine/ 
# added -Wl,-rpath './' here , no need for extra Variable
# -Wl,-rpath './' => added the magic, the binary search for libaries in current folder :D
BASE_LIB= -lGL -lGLU -Wl,-rpath './' -L /usr/local/lib

INCLUDE= $(SDL_INC) $(BASE_INC)
LIBS= $(SDL_LIB) $(BASE_LIB)


SRC.MAIN=\
            src/main.cpp \

SRC.ENGINE=\
            ../engine/cobraSDL/cobraMain.cpp \
            ../engine/cobraSDL/cobraScreen.cpp \
            ../engine/cobraSDL/cobraTexture.cpp \
            ../engine/cobraSDL/errorlog.cpp \
            ../engine/cobraSDL/cobraRenderObject.cpp \
            ../engine/cobraSDL/cobraBitmapFont.cpp \
            ../engine/cobraSDL/cobraAudioStream.cpp \

SRCS = $(SRC.MAIN) $(SRC.ENGINE)
OBJS = $(SRCS:.cpp=.o)
EXE  = FishTankDemo



#
# Debug build settings
#
DBGDIR= Debug
DBGEXE= $(DBGDIR)/$(EXE)_Debug.bin

#
# Release build settings
#
RELDIR= Release
RELEXE= $(RELDIR)/$(EXE).bin

#
# debug / release CFLAGS
#
ifeq ($(mode),release)
   CFLAGS +=  -O3 -DNDEBUG -finline-functions -fomit-frame-pointer
else
   CFLAGS += -g -O0 -DDEBUG
endif

.PHONY: all clean distclean debug prep release remake

# Default build
all: prep debug

#
# Debug rules
#
debug: $(DBGEXE)

$(DBGEXE): $(OBJS)
	$(CC) $(CFLAGS) -o $(DBGEXE) $^ $(LIBS)

#
# Release rules
#
release: $(RELEXE)

$(RELEXE): $(OBJS)
	$(CC) $(CFLAGS)  -o $(RELEXE) $^ $(LIBS)

#
# Object compiler
#
%.o: %.cpp
	$(CC) -c $(CFLAGS) -o $@ $< $(INCLUDE)

#
# Other rules
#
prep:
	@mkdir -p $(DBGDIR) $(RELDIR)

remake: clean all

clean:
	rm -f $(OBJS)

distclean:
	rm -f $(RELEXE) $(OBJS) $(DBGEXE)
