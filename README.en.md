# vMAR.LSS.ES

[Español](README.md) · [English](README.en.md)

## Purpose

Loads and validates five Spanish tables.

## Flow

```mermaid
flowchart TD
  n0["CSV"]
  n1["validation"]
  n2["catalog"]
  n0 --> n1 --> n2
```

## Dependencies

- [vMAR.LSS](https://github.com/RubenMoreValencia/vMAR.LSS)

Place LSS repositories in sibling directories with the names shown. Transitive dependencies are required. External revisions are pinned in the existing contracts and lock files. Record LSS commits after publication.

## Python

Requires Python 3.10+, CMake 3.21+ and a C23 compiler. The interface runs the C engine without additional Python packages. Run from the project root.

```bash
python3 python/vmar_lss_es.py build
python3 python/vmar_lss_es.py run -- "resources/es"
```

```python
from vmar_lss_es import catalog
tables = catalog("resources/es")
```

From the project root, run examples with PYTHONPATH=python to enable imports.

## Validation and publication

See RELEASE_ID.json for historical status and docs/VALIDACION_PUBLICACION.md for current checks. Preserve contracts and R references. Publish this directory as the repository root. The owner manages commits and publication.
