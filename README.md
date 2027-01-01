# Ethiopian Amete Mihret Calendar

The Ethiopian year begins with Meskerem. Twelve regular months are followed by Pagumen. Amete Mihret counts the era of mercy. Amete Alem counts a creation era that is 5500 labels ahead at the same instant. The choice of era changes the year number without moving the intercalation. This resource uses Amete Mihret for positive underlying years.

The InfiltratorOS calendar resource `ethiopian` implements the rules in the [Ethiopian Amete Mihret Calendar manual](docs/GUIDE.pdf). The PDF includes the historical convention, calculations, numerical limits, worked examples, vocabulary, public interface, reconstruction procedure and tests.

- [History, cultural use and regional variants](docs/HISTORY.md) · also in the [manual](docs/GUIDE.pdf#page=13) from page 13
- [Source history](SOURCE.md)

## Build and verify

Use a native GNU/Linux C++20 toolchain with Make, Bash and binutils. The public declarations are included. No Common source checkout or third-party development library is required for a normal build or test.

```sh
make -j2
make check
make audit-authorities
make sanitise
```

The portable resource is `build/Ethiopian Amete Mihret Calendar.so`. Use `make deb` in a clean Git checkout for the portable Debian package or `make native-deb` for profile-guided compilation. The existing release workflow retains its source and Common revision identities.

## Model boundary

Calculate intercalation in the underlying count even where the displayed label is offset. Pagumen is an ordinary thirteenth period in the ABI. Years projected before the era are arithmetic continuations.

## Installed files

The portable and native packages install `/System/Libraries/Calendars/Ethiopian Amete Mihret.so` and `/System/Resources/Manuals/Calendars/Ethiopian Amete Mihret.pdf`. The package identifier remains `calendar-ethiopian`.
