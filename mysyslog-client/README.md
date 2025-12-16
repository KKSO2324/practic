# mysyslog-client

CLI для тестирования `libmysyslog`.

## Пример
```bash
mysyslog-client -m "this is an error" -l 3 -d 1 -f 1 -p /tmp/mysyslog.log
mysyslog-client -m "this is an error" -l 3 -d 2 -f 2 -p /tmp/mysyslog.json
```
