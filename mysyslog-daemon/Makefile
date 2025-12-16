CC := gcc
CFLAGS := -Wall -Wextra -Werror -O2 -I../libmysyslog/include
LDFLAGS := -L../libmysyslog -lmysyslog -ldl

TARGET := mysyslog-daemon

all: $(TARGET)

$(TARGET): src/mysyslog-daemon.c
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

clean:
	rm -f $(TARGET) src/*.o

deb:
	dpkg-buildpackage -us -uc -b
