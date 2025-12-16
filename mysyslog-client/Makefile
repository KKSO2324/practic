CC := gcc
CFLAGS := -Wall -Wextra -Werror -O2 -I../libmysyslog/include
LDFLAGS := -L../libmysyslog -lmysyslog -ldl

TARGET := mysyslog-client

all: $(TARGET)

$(TARGET): src/mysyslog-client.c
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

clean:
	rm -f $(TARGET) src/*.o

deb:
	dpkg-buildpackage -us -uc -b
