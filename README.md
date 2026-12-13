Параметры:
  -h [ --help ]                   справка
  -d [ --dir ] arg                директории для
                                  сканирования
  -e [ --exclude ] arg            директории-исключения
  -l [ --level ] arg (=0)         уровень вложенности
  -m [ --min-size ] arg (=2)      минимальный размер
                                  файла, байт
  -k [ --mask ] arg               маски имён файлов
  -s [ --block-size ] arg (=4096) размер блока S, байт
  -a [ --hash ] arg (=crc32)      crc32 или md5

Установка

Linux

```bash
# Из релиза 
sudo dpkg -i bayan-*.deb

# Или из исходников
sudo apt-get install -y cmake build-essential libboost-all-dev
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
sudo cp build/bayan /usr/local/bin/

Windows
Скачай bayan.exe со страницы Releases и положи в любую папку (например C:\Tools\). Добавь папку в PATH, либо запускай по полному пути.