# Arithmetic-translator

Консольный транслятор и вычислитель арифметических выражений на C++20, реализованный как четырёхэтапный конвейер: лексический и синтаксический анализ на базе конечных автоматов, перевод в обратную польскую запись (ОПЗ) и вычисление на стековой машине. Поддерживает интерактивные сессионные переменные с атомарным присваиванием, встроенные математические константы и функции с проверкой области определения. В основе алгоритмов сортировочной станции и вычислителя лежат собственные шаблонные структуры данных `ForwardList<T>` и `Stack<T>`.

![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white) ![CMake 3.30+](https://img.shields.io/badge/CMake-3.30%2B-064F8C?style=for-the-badge&logo=cmake&logoColor=white) ![Tests: GoogleTest](https://img.shields.io/badge/Tests-GoogleTest-4285F4?style=for-the-badge&logo=google&logoColor=white) ![Pipeline: FSM + RPN](https://img.shields.io/badge/Pipeline-FSM%20%2B%20RPN-2EA44F?style=for-the-badge)

---

## Архитектура конвейера

Точка входа трансляции — метод `Translator::execute(const std::string& expr)` (также доступен статический метод `Translator::evaluate` для разового вычисления без сохранения сессии). Входная строка последовательно проходит токенизацию в `LexAnalysis`, проверку режима выражения/присваивания по количеству токенов `=`, синтаксическую валидацию и разметку унарных операторов в `SynAnalysis`, преобразование в ОПЗ в `Postfix_converter` и вычисление в `Evaluator`. При этом `Evaluator` работает с таблицей переменных сессии **только на чтение**, а обновление таблицы (`variables.insert_or_assign`) выполняется самим `Translator::execute` на ветке присваивания (`equals_count == 1`) только после успешного вычисления правой части.

![Архитектура конвейера](docs/architecture.svg)

---

## Подробные схемы работы этапов

### 1. Лексический анализатор (`LexAnalysis`) — конечный автомат

Конечный автомат (`StatusLexAnalysis`) разбивает строку `expression + ' '` на вектор токенов `std::vector<Token>`. Поддерживаются целые и вещественные числа с десятичной точкой, односимвольные операторы, скобки и идентификаторы, которые при завершении лексемы классифицируются как `Const`, `Function` или `Variable`. При встрече недопустимого символа автомат переходит в `ERROR` и выбрасывает `std::runtime_error`.

![Граф состояний LexAnalysis](docs/lex_fsm.svg)

**Таблица переходов конечного автомата `LexAnalysis`:**

| Состояние | `0..9` | `.` | `a-z, A-Z, _` | Пробел | `+ - * / ( ) ^ =` | Иной символ |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| **`START`** *(начальное)* | `INT` | `ERROR` | `IN_WORD` | `START` | `START` | `ERROR` |
| **`INT`** | `INT` | `FRAC_START` | `ERROR` | `START` | `START` | `ERROR` |
| **`FRAC_START`** | `FRAC` | `ERROR` | `ERROR` | `ERROR` | `ERROR` | `ERROR` |
| **`FRAC`** | `FRAC` | `ERROR` | `ERROR` | `START` | `START` | `ERROR` |
| **`IN_WORD`** | `IN_WORD` | `ERROR` | `IN_WORD` | `START` | `START` | `ERROR` |

> **Семантика переходов:**
> - На переходах из `INT` / `FRAC` в `START` фиксируется числовой токен (`Number`), из `IN_WORD` в `START` — константа (`Const`), функция (`Function`) или переменная (`Variable`).
> - Разделитель (пробел или оператор/скобка) при возврате в `START` не потребляется и обрабатывается на следующем шаге уже из состояния `START`.

### 2. Синтаксический анализатор (`SynAnalysis`) — конечный автомат

Конечный автомат (`StatusSynAnalysis`) проверяет корректность последовательности токенов, контролирует баланс круглых скобок (`paren_count`) и in-place переписывает контекстно-унарные `Plus` / `Minus` в `UnarPlus` / `UnarMinus`. Выражение считается корректным, только если по окончании потока токенов автомат находится в одном из допускающих состояний (`AFTER_OPERAND` или `AFTER_RPAREN`) и `paren_count == 0`.

![Граф состояний SynAnalysis](docs/syn_fsm.svg)

**Таблица переходов конечного автомата `SynAnalysis`:**

| Состояние | Операнд (`Number` / `Variable` / `Const`) | `+` / `-` | `*` / `/` / `^` | `(` | `)` | `Function` | Иной токен |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| **`START`** *(начальное)* | `AFTER_OPERAND` | `AFTER_UNARY_OPERATOR` | `ERROR` | `START` | `ERROR` | `AFTER_FUNC` | `ERROR` |
| **`AFTER_OPERAND`** *(допускающее)* | `ERROR` | `AFTER_OPERATOR` | `AFTER_OPERATOR` | `ERROR` | `AFTER_RPAREN` | `ERROR` | `ERROR` |
| **`AFTER_RPAREN`** *(допускающее)* | `ERROR` | `AFTER_OPERATOR` | `AFTER_OPERATOR` | `ERROR` | `AFTER_RPAREN` | `ERROR` | `ERROR` |
| **`AFTER_OPERATOR`** | `AFTER_OPERAND` | `AFTER_UNARY_OPERATOR` | `ERROR` | `START` | `ERROR` | `AFTER_FUNC` | `ERROR` |
| **`AFTER_UNARY_OPERATOR`** | `AFTER_OPERAND` | `AFTER_UNARY_OPERATOR` | `ERROR` | `START` | `ERROR` | `AFTER_FUNC` | `ERROR` |
| **`AFTER_FUNC`** | `ERROR` | `ERROR` | `ERROR` | `START` | `ERROR` | `ERROR` | `ERROR` |

> **Дополнительные условия автомата:**
> - **Баланс скобок:** при каждом переходе по `(` счётчик открытых скобок увеличивается на `1`, при переходе по `)` — уменьшается на `1`. Если счётчик становится отрицательным, автомат немедленно переходит в `ERROR`; по завершении ввода требуется равенство счётчика нулю.
> - **Унарные операторы:** при переходе в `AFTER_UNARY_OPERATOR` токен `+` / `-` переклассифицируется в `UnarPlus` / `UnarMinus`.

### 3. Преобразование в ОПЗ (`Postfix_converter`) — алгоритм сортировочной станции

Перевод инфиксного представления в обратную польскую запись выполняется с помощью собственного стека `Stack<Token>` и таблицы приоритетов `getPriority()`. Для унарных операторов и функций используется правоассоциативное правило выталкивания с защитой оператора `Pow` (`top != TokenType::Pow`), что обеспечивает корректную обработку выражений вида `2 ^ -3` и `2 ^ -sin(x)`.

![Блок-схема Postfix_converter](docs/postfix_flow.svg)

### 4. Вычислитель ОПЗ (`Evaluator`) — стековая машина

Стековая машина на базе `Stack<Token>` вычисляет постфиксную запись за один линейный проход. Выполняется подстановка значений из таблицы переменных `variables` (только чтение), проверка деления на ноль (`second == 0`) и валидация области определения математических функций перед их вызовом.

![Блок-схема Evaluator](docs/evaluator_flow.svg)

---

## Поддерживаемые возможности

### Операторы и приоритеты

Приоритеты соответствуют реализации `Postfix_converter::getPriority(TokenType)`:

| Приоритет | Токен (`TokenType`) | Обозначение | Ассоциативность / особенность |
| :---: | :--- | :---: | :--- |
| `5` | `Function` | `f(x)` | Правоассоциативная (префиксная, требует `(` после имени) |
| `4` | `Pow` | `^` | Левоассоциативная (`2 ^ 3 ^ 2 == 64`); не выталкивается унарными операторами справа (`2 ^ -3 == 0.125`) |
| `3` | `UnarPlus`, `UnarMinus` | `+x`, `-x` | Правоассоциативная (`-3 ^ 2 == -9`, `--5 == 5`) |
| `2` | `Mult`, `Div` | `*`, `/` | Левоассоциативная; для `/` выполняется проверка `second == 0` |
| `1` | `Plus`, `Minus` | `+`, `-` | Левоассоциативная |
| `0` | `LParen` | `(` | Маркер-ограничитель на стеке операторов |

### Встроенные константы

Определяются на этапе лексического анализа с использованием `<numbers>` из стандарта C++20:

- `pi`, `PI` — $\pi$ (`std::numbers::pi`)
- `e`, `E` — $e$ (`std::numbers::e`)

### Математические функции

| Функция | Описание | Проверка области определения (ООФ) |
| :--- | :--- | :--- |
| `sin(x)` | Синус (аргумент в радианах) | Не требуется ($\mathbb{R}$) |
| `cos(x)` | Косинус (аргумент в радианах) | Не требуется ($\mathbb{R}$) |
| `tan(x)` | Тангенс (аргумент в радианах) | Не требуется |
| `atan(x)` | Арктангенс | Не требуется ($\mathbb{R}$) |
| `abs(x)` | Модуль числа | Не требуется ($\mathbb{R}$) |
| `exp(x)` | Экспонента $e^x$ | Не требуется ($\mathbb{R}$) |
| `sqrt(x)` | Квадратный корень | $x \ge 0$ (иначе `sqrt domain error`) |
| `ln(x)` | Натуральный логарифм | $x > 0$ (иначе `ln domain error`) |
| `log10(x)` | Десятичный логарифм | $x > 0$ (иначе `log10 domain error`) |
| `asin(x)` | Арксинус | $-1 \le x \le 1$ (иначе `asin domain error`) |
| `acos(x)` | Арккосинус | $-1 \le x \le 1$ (иначе `acos domain error`) |

### Сессионные переменные и атомарность присваивания

- Имена переменных подчиняются правилу `[a-zA-Z_][a-zA-Z0-9_]*` и хранятся в `std::unordered_map<std::string, double>` внутри экземпляра `Translator`.
- Присваивание допускается только в формате `<Variable> = <expr>` с ровно одним токеном `=`. Переопределение встроенных констант (`pi = 3`) и функций (`sin = 5`), а также цепочки вида `a = b = 2` отклоняются с выбросом `std::runtime_error`.
- **Атомарность:** запись в таблицу переменных (`variables.insert_or_assign`) выполняется только после успешного завершения всех этапов конвейера и вычисления правой части. При любой ошибке (синтаксис, неизвестная переменная, деление на ноль, нарушение ООФ) состояние сессии и прежнее значение переменной остаются неизменными.

---

## Структура проекта

```text
Arithmetic-translator/
├── CMakeLists.txt                # Конфигурация сборки (C++20, ASan/UBSan, GoogleTest)
├── README.md                     # Документация проекта
├── docs/
│   ├── architecture.svg          # Общая архитектура конвейера Translator::execute
│   ├── lex_fsm.svg               # Граф состояний конечного автомата LexAnalysis
│   ├── syn_fsm.svg               # Граф состояний конечного автомата SynAnalysis
│   ├── postfix_flow.svg          # Блок-схема сортировочной станции Postfix_converter
│   └── evaluator_flow.svg        # Блок-схема стековой машины Evaluator
├── include/
│   ├── forwardlist.hpp           # Шаблонный односвязный список ForwardList<T>
│   ├── stack.hpp                 # Шаблонный стек Stack<T> поверх ForwardList<T>
│   ├── token.hpp                 # Типы токенов TokenType и структура Token
│   ├── lexical_analysis.hpp      # Интерфейс и состояния КА лексического анализатора
│   ├── syntactic_analysis.hpp    # Интерфейс и состояния КА синтаксического анализатора
│   ├── postfix_converter.hpp     # Интерфейс конвертера в ОПЗ
│   ├── evaluator.hpp             # Интерфейс стековой машины вычислителя
│   └── translator.hpp            # Фасад конвейера Translator (сессионный и статический API)
├── src/
│   ├── lexical_analysis.cpp      # Реализация LexAnalysis, таблицы констант и имён функций
│   ├── syntactic_analysis.cpp    # Реализация SynAnalysis и разметки унарных операторов
│   ├── postfix_converter.cpp     # Реализация Postfix_converter и таблицы приоритетов
│   ├── evaluator.cpp             # Реализация Evaluator и проверок ООФ математических функций
│   ├── translator.cpp            # Оркестрация конвейера и логика присваивания переменных
│   └── main.cpp                  # Интерактивный консольный интерфейс
└── tests/
    ├── test_lexical_analysis.cpp # Юнит-тесты лексического анализатора
    ├── test_syntactic_analysis.cpp # Юнит-тесты синтаксического анализатора
    ├── test_postfix_converter.cpp  # Юнит-тесты преобразования в ОПЗ
    ├── test_evaluator.cpp        # Юнит-тесты вычислителя, функций и проверок ООФ
    └── test_translator.cpp       # Интеграционные тесты сессии и атомарности присваивания
```

---

## Сборка и запуск тестов

Для сборки требуются компилятор с поддержкой **C++20** и **CMake 3.30+**. GoogleTest (`v1.15.2`) подтягивается автоматически через `FetchContent`. В `CMakeLists.txt` включены отладочная информация и санитайзеры `-fsanitize=address,undefined`.

```bash
cmake -S . -B build
cmake --build build
```

Запуск модульных и интеграционных тестов:

```bash
ctest --test-dir build --output-on-failure
```

Запуск интерактивного консольного приложения:

```bash
./build/Arithmetic-translator
```

---

## Пример работы в консоли

```text
Write the expression
alpha = pi / 6
The value 0.523599 was successfully written to var alpha
Write the expression
sin(alpha) ^ 2 + cos(alpha) ^ 2
Result: 1
Write the expression
alpha = sqrt(-1)
Errror: sqrt domain error
Write the expression
alpha
Result: 0.523599
```
