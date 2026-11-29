# CPP06 ex00 — Parsing & Conversion Notes (C++98)

Reference notes for turning the classified `e_type` into a `double` value, handling overflow/special values, and printing all 4 scalar types safely in `-std=c++98`.

---

## 1. C++98 Headers Needed

- `<cstdlib>` — `std::strtod` (avoid `std::strtof`; it is C99/C++11)
- `<cerrno>` — `errno`, `ERANGE`
- `<cmath>` — `HUGE_VAL`, `std::floor` (avoid `std::isnan` / `std::isinf`; they are C99/C++11)
- `<limits>` — `std::numeric_limits<T>`
- `<iomanip>` — `std::fixed`, `std::setprecision`
- `<cctype>` — `std::isprint` (always cast argument to `unsigned char`)

---

## 2. Parsing Each Type into `double`

`std::strtod` signature (`<cstdlib>`):
```cpp
double std::strtod(const char *nptr, char **endptr);
```
Pass `str.c_str()` and `&end` (or `NULL`):
```cpp
errno = 0;
char *end = NULL;
double value = std::strtod(str.c_str(), &end);
bool doubleOverflow = (errno == ERANGE
    && (value == HUGE_VAL || value == -HUGE_VAL));
```

Track two flags alongside `double value`:
- `bool isSpecial` (or inspect `type == TYPE_SPECIAL_FLOAT || type == TYPE_SPECIAL_DOUBLE`)
- `bool doubleOverflow = false` (for huge inputs like `"1e500"` or 400-digit ints)

### `TYPE_CHAR`
```cpp
char ch = (str.length() == 3) ? str[1] : str[0];
double value = static_cast<double>(ch);
```

### `TYPE_INT`
- Reset `errno = 0;` and parse with `value = std::strtod(str.c_str(), &end);`
- A `double` has 53 bits of significand precision, so every 32-bit `int` (`-2147483648` to `2147483647`) fits in `double` **without precision loss**.
- If the integer is huge (e.g., 400 digits), `std::strtod` overflows `double`, sets `errno = ERANGE`, and returns `HUGE_VAL` or `-HUGE_VAL` -> set `doubleOverflow = true`.
- If it only overflows `int` (e.g. `"2147483648"` or `"9999999999"`), `value` holds the `double`, `int` (and `char`) prints `impossible`, and `float`/`double` still print.

### `TYPE_FLOAT` & `TYPE_DOUBLE`
- Reset `errno = 0;` and parse with `value = std::strtod(str.c_str(), &end);` (`strtod` stops cleanly at the trailing `'f'`).
- **Overflow vs Underflow check with `ERANGE`:**
  - **Overflow** (e.g. `"1e500"`): `errno == ERANGE && (value == HUGE_VAL || value == -HUGE_VAL)` -> set `doubleOverflow = true` (don't print `+inf` for finite overflow!).
  - **Underflow** (e.g. `"1e-500"`): `errno == ERANGE` with `value == 0.0` (or subnormal) -> valid, keep `value` as `0.0`.
- Note for `TYPE_FLOAT`: if the input was a float literal that fits in `double` but overflows `float` (e.g. `"1e100f"`), `float` prints `impossible` while `double` can still print (or you can reject it).

### `TYPE_SPECIAL_FLOAT` / `TYPE_SPECIAL_DOUBLE`
- `nan` / `nanf` -> `value = std::numeric_limits<double>::quiet_NaN();`
- `+inf` / `inf` / `+inff` / `inff` -> `value = std::numeric_limits<double>::infinity();`
- `-inf` / `-inff` -> `value = -std::numeric_limits<double>::infinity();`
- **Checking NaN & Inf in C++98:**
  - NaN: `value != value`
  - +Inf: `value == std::numeric_limits<double>::infinity()`
  - -Inf: `value == -std::numeric_limits<double>::infinity()`

---

## 3. Casting & Helper Signatures

After checking bounds from `<limits>`, cast `value` using `static_cast`:
```cpp
char   c = static_cast<char>(value);   // after checking char min..max
int    n = static_cast<int>(value);    // after checking int min..max
float  f = static_cast<float>(value);  // after checking -float max..+float max
double d = value;                      // already double
```

Suggested private `static` print helpers in `ScalarConverter`:
```cpp
static void printChar(double value, bool isSpecial, bool doubleOverflow);
static void printInt(double value, bool isSpecial, bool doubleOverflow);
static void printFloat(double value, bool doubleOverflow);
static void printDouble(double value, bool doubleOverflow);
```
*(For `printFloat` and `printDouble`, you don't need `isSpecial` if `value` holds `quiet_NaN()` / `+/-infinity()` and you check `value != value` for NaN and `value == std::numeric_limits<double>::infinity()` / `-infinity()` for inf.)*

---

## 4. Bounds Checks & Printing Rules

Print labels without padding (`char: `, `int: `, `float: `, `double: `).

### `char`
- Print `char: impossible` if:
  - `isSpecial` (`nan` / `inf` / `-inf`) or `doubleOverflow`
  - `value < static_cast<double>(std::numeric_limits<char>::min())` (`-128`)
  - `value > static_cast<double>(std::numeric_limits<char>::max())` (`127`)
- Otherwise:
  - `char c = static_cast<char>(value);`
  - If `std::isprint(static_cast<unsigned char>(c))`: print `char: 'X'` (wrapped in single quotes)
  - Else: print `char: Non displayable`

### `int`
- Print `int: impossible` if:
  - `isSpecial` or `doubleOverflow`
  - `value < static_cast<double>(std::numeric_limits<int>::min())`
  - `value > static_cast<double>(std::numeric_limits<int>::max())`
- Otherwise:
  - `int i = static_cast<int>(value);`
  - Print `int: ` + `i`

### `float`
- If `isSpecial`:
  - NaN -> `float: nanf`
  - +Inf -> `float: +inff`
  - -Inf -> `float: -inff`
- Else if `doubleOverflow` or `value < -static_cast<double>(std::numeric_limits<float>::max())` or `value > static_cast<double>(std::numeric_limits<float>::max())`:
  - Print `float: impossible`
  - **Trap:** For floating-point types, `std::numeric_limits<float>::min()` is the smallest *positive* normalized float (`~1.17e-38`), **NOT** the most negative float! Always use `-std::numeric_limits<float>::max()`.
- Otherwise:
  - `float f = static_cast<float>(value);`
  - Print `f` followed by `'f'` (with `.0f` if it has no fractional part, e.g. `42.0f`).

### `double`
- If `isSpecial`:
  - NaN -> `double: nan`
  - +Inf -> `double: +inf`
  - -Inf -> `double: -inf`
- Else if `doubleOverflow`:
  - Print `double: impossible`
- Otherwise:
  - Print `value` (with `.0` if it has no fractional part, e.g. `42.0`).

---

## 5. Quick Formatting & Edge Cases Checklist

- **Whole numbers (`0`, `42`, `42.0f`):** default `std::cout` prints `42` instead of `42.0`. Use `std::fixed << std::setprecision(1)` when `value == std::floor(value)` (for finite values in non-scientific display range), or restore stream flags cleanly so you don't truncate decimals on values like `4.25`!
- **Negative zero (`-0.0f` / `-0.0`):** `std::strtod("-0.0", &end)` preserves `-0.0` if you want it, or `-0` (`TYPE_INT`) prints `0.0f` / `0.0`.
- **Sample test inputs to verify once parsing is done:**
  - Chars: `a`, `Z`, `'5'`, `" "`
  - Ints: `0`, `-42`, `42`, `2147483647`, `-2147483648`, `2147483648` (int overflow)
  - Floats: `0.0f`, `-4.2f`, `42.0f`, `1e100f` (float overflow), `nanf`, `+inff`, `-inff`
  - Doubles: `0.0`, `-4.2`, `1e100` (fits double, overflows float), `1e500` (double overflow), `nan`, `+inf`, `-inf`
  - Invalid: `""`, `"abc"`, `"42f"`, `"e1"`, `".e1"`, `"1.2.3"`, `"++4"`
