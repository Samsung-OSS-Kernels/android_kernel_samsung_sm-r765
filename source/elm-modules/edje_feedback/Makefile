#LIBDIR=/usr/local/lib
PREF = $(PREFIX)/lib/edje/modules
POST = linux-gnueabi-armv7l-1.0.0
TARGET = module.so
SRCS = feedback
PKG=eina edje feedback

all:
	gcc -Wall -Werror -g -c -fPIC $(SRCS).c `pkg-config --cflags $(PKG)` $(CFLAGS)
	gcc -shared -Wl,-z,defs -Wl,-soname,nlp.so -o $(TARGET) $(SRCS).o `pkg-config --libs $(PKG)` $(LDFLAGS)

install:
	test -z $(PREF)/$(SRCS)/$(POST)/ || mkdir -p $(PREF)/$(SRCS)/$(POST)/ && install module.so $(PREF)/$(SRCS)/$(POST)/module.so

clean:
	rm -rf *.o *.so
