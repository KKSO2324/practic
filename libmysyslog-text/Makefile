CC := gcc
CFLAGS := -Wall -Wextra -Werror -O2 -fPIC
TARGET := libmysyslog-text.so

all: $(TARGET)

$(TARGET): src/driver_text.c
	$(CC) $(CFLAGS) -shared -o $@ $^

clean:
	rm -f $(TARGET) src/*.o

deb:
	dpkg-buildpackage -us -uc -b
