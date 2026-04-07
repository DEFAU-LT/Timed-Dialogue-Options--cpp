# Timed Dialogue Options (TDO)

A Skyrim SKSE plugin that adds a countdown timer to dialogue topics. When a player is presented with a timed dialogue option, a visual timer bar counts down — and when time runs out, the framework automatically selects an option for them.

Built with [CommonLibSSE-NG](https://github.com/CharmedBaryon/CommonLibSSE-NG) and [PrismaUI](https://github.com/PrismaUI-SKSE/framework).

## Disclaimer

This project was vibe coded. Expect rough edges, questionable decisions.

## Project Structure

```
├── include/          # Header files
├── src/              # Source files
├── cmake/            # Version templates
├── extern/           # CommonLibSSE-NG submodule
├── ActionScript/     # Flash UI sources
├── PrismaUI/         # PrismaUI view files (HTML/CSS/JS)
├── CMakeLists.txt
├── CMakePresets.json
└── vcpkg.json        # Dependencies (commonlibsse-ng, spdlog)
```

## Dependencies

Managed automatically by vcpkg:

- [CommonLibSSE-NG](https://github.com/CharmedBaryon/CommonLibSSE-NG) — SKSE plugin library
- [spdlog](https://github.com/gabime/spdlog) — Logging


## License

[MIT](LICENSE)
