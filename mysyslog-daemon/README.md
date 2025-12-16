# mysyslog-daemon

Демон, читающий настройки из `/etc/mysyslog/mysyslog.cfg` и пишущий логи через `libmysyslog`.

## Управление
```bash
sudo systemctl enable --now mysyslog-daemon
sudo systemctl status mysyslog-daemon
sudo systemctl kill -s HUP mysyslog-daemon   # перечитать конфиг
sudo systemctl stop mysyslog-daemon
```
