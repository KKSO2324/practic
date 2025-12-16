CC := gcc
CFLAGS := -Wall -Wextra -Werror -O2 -fPIC -Iinclude
LDFLAGS := -ldl

SONAME := libmysyslog.so.1
REALNAME := libmysyslog.so.1.0.0
DEVELNAME := libmysyslog.so

SRCS := src/mysyslog.c
OBJS := $(SRCS:.c=.o)

all: $(REALNAME) symlinks

$(REALNAME): $(OBJS)
	$(CC) -shared -Wl,-soname,$(SONAME) -o $@ $^ $(LDFLAGS)

symlinks:
	ln -sf $(REALNAME) $(SONAME)
	ln -sf $(SONAME) $(DEVELNAME)

clean:
	rm -f $(OBJS) $(REALNAME) $(SONAME) $(DEVELNAME)

deb:
	dpkg-buildpackage -us -uc -b
