![INIForge](assets/INIForge.png)

<p align="center">INIForge — header-only библиотека на C и C++ для чтения, изменения и записи INI-файлов.</p>

<p align="center">
  <img src="https://img.shields.io/badge/C-38BDF8?style=flat&logo=c&logoColor=white" alt="C">
  <img src="https://img.shields.io/badge/C%2B%2B-38BDF8?style=flat&logo=cplusplus&logoColor=white" alt="C++">
  <img src="https://img.shields.io/badge/Header--Only-38BDF8?style=flat" alt="Header-only">
  <img src="https://img.shields.io/badge/License-MIT-38BDF8?style=flat" alt="MIT License">
</p>

![Возможности](assets/KeyFeaturesBanner.png)

- Формат: одна пара `ключ=значение` на строку.
- Строки после `#` или `;` игнорируются.
- Внешних зависимостей нет.
- Если проще, то это просто INI формат.

![Подключение](assets/InstallationBanner.png)

Проект состоит из двух частей:
* **Ядро на C (`include/iniforge.h`)** — основная реализация библиотеки, не требующая C++.
* **Обёртка для C++ (`include/iniforge.hpp`)** — опциональный заголовочный файл (RAII, класс `CfgCPP`, работа со `std::string` и перегрузками), который работает поверх C-ядра и **требует наличия `iniforge.h`**.

Для использования в **C** скопируйте `include/iniforge.h` в проект и подключите:

```c
#include "iniforge.h"
```

Для использования в **C++** скопируйте оба файла (`iniforge.h` и `iniforge.hpp`) в одну папку и подключите:

```cpp
#include "iniforge.hpp"
```

![Пример использования](assets/QuickStartBanner.png)

Файл `test.ini`:

```ini
#Я коментарий
[SECTION]
name = INIForge
retries = 3
host = localhost
```

### Пример на C:

```c
#include "include/iniforge.h"

int main() {
    Cfg* cfg = cfg_init("test.ini");
    if (cfg == NULL) {
        return 0;
    }

    /*
     * Для версий 3.2.0 и выше (только для компиляторов GCC и Clang):
     * Можно присвоить _iniforge_active_cfg = cfg; — память очистится автоматически
     * при штатном завершении программы (через return из main() или вызов exit()).
     */

    cfg_get(cfg, "SECTION", "test");

    cfg_save(cfg);

    cfg_free(cfg);
}
```

### Пример на C++:

```cpp
#include "include/iniforge.hpp"
#include <iostream>

int main() {
    try {
        CfgCPP cfg("test.ini");

        std::string name = cfg.getString("SECTION", "name", "Default");
        int retries = cfg.getInt("SECTION", "retries");

        cfg.set("SECTION", "retries", retries + 1);
        cfg.set("SECTION", "active", true);

        cfg.save();
        // Память освободится автоматически при выходе из области видимости
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
    }
}
```

![API](assets/APIReferenceBanner.png)

### C API (`iniforge.h`)

Ниже приведены базовые функции ядра на языке C.

| Сигнатура | Назначение | Результат |
|---|---|---|
| `Cfg* cfg_init(const char* path)` | Загружает секции и пары из INI-файла. | Возвращает `Cfg*`, при ошибке `NULL`. |
| `int cfg_save(Cfg* cfg)` | Записывает секции и пары в файл, путь к которому задан при загрузке. | `1` при успехе, `0` при ошибке. Объект остаётся у вызывающего кода. |
| `void cfg_set(Cfg* cfg, const char* section, const char* key, const char* value)` | Добавляет ключ в указанную секцию или заменяет значение первого совпадения. | Нет. Ошибки выделения памяти не возвращаются. |
| `char* cfg_get(Cfg* cfg, const char* section, const char* key)` | Ищет ключ в указанной секции. | Указатель на внутреннее значение либо `NULL`. Не освобождайте указатель самостоятельно. |
| `bool cfg_get_bool(Cfg* cfg, const char* section, const char* key)` | Получает bool-значение из указанной секции. Значения в файле пишутся маленькими буквами. | `true` / `false`. |
| `int cfg_get_int(Cfg* cfg, const char* section, const char* key)` | Получает int-значение из указанной секции. `123abc` → `123`, `abc123` → `0`. | Возвращает `int`, при ошибках `-1`. |
| `float cfg_get_float(Cfg* cfg, const char* section, const char* key)` | Получает float-значение из указанной секции. `1.5abc` → `1.5`, `abc1.5` → `0`. | Возвращает `float`, при ошибках `0.0f`. |
| `double cfg_get_double(Cfg* cfg, const char* section, const char* key)` | Получает double-значение из указанной секции. `1.5abc` → `1.5`, `abc1.5` → `0`. | Возвращает `double`, при ошибках `0.0`. |
| `void cfg_del(Cfg* cfg, const char* section, const char* key)` | Удаляет ключ из указанной секции. | Нет. |
| `bool cfg_has(Cfg* cfg, const char* section, const char* key)` | Проверяет существование ключа в указанной секции. | `1` — существует, `0` — не существует. |
| `void cfg_rename(Cfg* cfg, const char* section, const char* old_key, const char* new_key)` | Переименовывает ключ в указанной секции. | Нет. |
| `CfgSection* cfg_find_section(Cfg* cfg, const char* name)` | Ищет секцию по имени. | Указатель на секцию либо `NULL`. |
| `CfgSection* cfg_create_section(Cfg* cfg, const char* name)` | Создаёт секцию. Если она уже существует, возвращает существующую. | Указатель на секцию либо `NULL` при ошибке. |
| `void cfg_del_section(Cfg* cfg, const char* name)` | Удаляет секцию. | Нет. |
| `void cfg_clear(Cfg* cfg)` | Очищает все значения во всех секциях. | Нет. |
| `void cfg_free(Cfg* cfg)` | Освобождает записи, секции и путь файла. | Нет. |

### C++ API (`iniforge.hpp`)

Ниже приведены методы класса-обёртки `CfgCPP`. Копирование объекта запрещено, поддерживается семантика перемещения (`std::move`).

| Сигнатура | Назначение | Результат |
|---|---|---|
| `explicit CfgCPP(const std::string& path)` | Конструктор. Загружает INI-файл по указанному пути. | Выбрасывает `std::runtime_error`, если файл не удалось инициализировать. |
| `~CfgCPP()` | Деструктор. Автоматически освобождает ресурсы (`cfg_free`). | Нет. |
| `bool save()` | Сохраняет изменения в файл. | `true`, если `cfg_save` вернул `0`, иначе `false`. |
| `void clear()` | Очищает все значения во всех секциях. | Нет. |
| `CfgSection* findSection(const std::string& name) const` | Ищет секцию по имени. | Указатель на `CfgSection` либо `nullptr`. |
| `CfgSection* createSection(const std::string& name)` | Создаёт секцию или возвращает существующую. | Указатель на `CfgSection` либо `nullptr`. |
| `void deleteSection(const std::string& name)` | Удаляет секцию по имени. | Нет. |
| `void set(section, key, value)` | Устанавливает значение ключа (поддерживаются `std::string`, `const char*`, `int`, `double`, `bool`). | Нет. |
| `std::string getString(section, key, defaultVal = "") const` | Получает строковое значение ключа. | Значение в виде `std::string` или `defaultVal`, если ключ не найден. |
| `bool getBool(const std::string& section, const std::string& key) const` | Получает `bool`-значение из указанной секции. | `true` / `false`. |
| `int getInt(const std::string& section, const std::string& key) const` | Получает `int`-значение из указанной секции. | Возвращает `int`, при ошибках `-1`. |
| `float getFloat(const std::string& section, const std::string& key) const` | Получает `float`-значение из указанной секции. | Возвращает `float`, при ошибках `0.0f`. |
| `double getDouble(const std::string& section, const std::string& key) const` | Получает `double`-значение из указанной секции. | Возвращает `double`, при ошибках `0.0`. |
| `bool has(const std::string& section, const std::string& key) const` | Проверяет существование ключа в секции. | `true` — существует, `false` — нет. |
| `void remove(const std::string& section, const std::string& key)` | Удаляет ключ из указанной секции. | Нет. |
| `void rename(section, oldKey, newKey)` | Переименовывает ключ в указанной секции. | Нет. |
| `Cfg* raw() const` | Возвращает внутренний указатель для прямого вызова C API. | Указатель `Cfg*`. |

![Лицензия](assets/LicenseBanner.png)

Проект распространяется на условиях лицензии [MIT](LICENSE).

![INIForge](assets/INIForgeEnd.png)
