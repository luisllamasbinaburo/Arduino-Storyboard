# Changelog

## 1.0.1

- Fix late polling, relative delays and clock rollover handling.
- Snapshot consumed tasks before callbacks can reuse their queue slots.
- Handle zero capacity, release storage and provide independent copies.
- Fix and simplify examples; document repeat tasks returning to the queue tail.
- Add native regression tests, reproducible SVG visualization and three-core CI.
- Add PlatformIO metadata and an English API guide.
