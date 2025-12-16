.PHONY: all clean deb repo \
        libmysyslog libmysyslog-text libmysyslog-json mysyslog-client mysyslog-daemon mysyslog-meta

all: libmysyslog libmysyslog-text libmysyslog-json mysyslog-client mysyslog-daemon mysyslog-meta

libmysyslog:
	$(MAKE) -C libmysyslog all

libmysyslog-text:
	$(MAKE) -C libmysyslog-text all

libmysyslog-json:
	$(MAKE) -C libmysyslog-json all

mysyslog-client:
	$(MAKE) -C mysyslog-client all

mysyslog-daemon:
	$(MAKE) -C mysyslog-daemon all

mysyslog-meta:
	$(MAKE) -C mysyslog-meta all

clean:
	$(MAKE) -C libmysyslog clean
	$(MAKE) -C libmysyslog-text clean
	$(MAKE) -C libmysyslog-json clean
	$(MAKE) -C mysyslog-client clean
	$(MAKE) -C mysyslog-daemon clean
	$(MAKE) -C mysyslog-meta clean
	rm -rf debrepo

deb:
	$(MAKE) -C libmysyslog deb
	$(MAKE) -C libmysyslog-text deb
	$(MAKE) -C libmysyslog-json deb
	$(MAKE) -C mysyslog-client deb
	$(MAKE) -C mysyslog-daemon deb
	$(MAKE) -C mysyslog-meta deb

# формирует простой deb-репозиторий в ./debrepo
repo:
	mkdir -p debrepo
	# собираем все deb из родительского каталога (после dpkg-buildpackage они обычно лежат рядом с подпроектом)
	find . -maxdepth 2 -type f -name "*.deb" -exec cp -f {} debrepo/ \;
	cd debrepo && dpkg-scanpackages . /dev/null | gzip -9c > Packages.gz
	@echo "Repo created in ./debrepo (Packages.gz)"
