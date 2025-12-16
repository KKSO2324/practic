# mysyslog

Учебный проект:

- `libmysyslog` — расширяемая библиотека логирования (dlopen/dlsym/dlclose)
- `libmysyslog-text` — плагин: текстовый формат
- `libmysyslog-json` — плагин: JSON (json-c)
- `mysyslog-client` — тестовый клиент (getopt)
- `mysyslog-daemon` — демон с конфигом `/etc/mysyslog/mysyslog.cfg` и systemd unit
- `mysyslog-meta` — метапакет (ставит всё)
- корневой `Makefile` собирает всё и формирует репозиторий в `debrepo/`

## Быстрый старт

Сборка всех deb:
```bash
make deb
```

Сборка репозитория из deb:
```bash
make repo
```

На клиенте (пример без подписи):
```bash
sudo mkdir -p /opt/mysyslog-repo
sudo cp -r debrepo/* /opt/mysyslog-repo/
echo "deb [trusted=yes] file:/opt/mysyslog-repo ./" | sudo tee /etc/apt/sources.list.d/mysyslog.list
sudo apt update
sudo apt install mysyslog-meta
sudo systemctl enable --now mysyslog-daemon
```
