# vMAR.LSS.ES

[Español](README.md) · [English](README.en.md)

## Función

Carga y valida cinco tablas españolas.

## Flujo

```mermaid
flowchart TD
  n0["CSV"]
  n1["validación"]
  n2["catálogo"]
  n0 --> n1 --> n2
```

## Dependencias

- [vMAR.LSS](https://github.com/RubenMoreValencia/vMAR.LSS)

Ubica los repositorios LSS como carpetas hermanas con los nombres indicados. Se requieren las dependencias transitivas. Las revisiones externas se fijan en los contratos y archivos lock existentes. Registra los commits LSS después de publicar.

## Python

Requiere Python 3.10+, CMake 3.21+ y un compilador C23. La interfaz ejecuta el motor C sin paquetes Python adicionales. Ejecuta desde la raíz del proyecto.

```bash
python3 python/vmar_lss_es.py build
python3 python/vmar_lss_es.py run -- "resources/es"
```

```python
from vmar_lss_es import catalog
tables = catalog("resources/es")
```

Desde la raíz, ejecuta los ejemplos con PYTHONPATH=python para habilitar las importaciones.

## Validación y publicación

Consulta RELEASE_ID.json para el estado histórico y docs/VALIDACION_PUBLICACION.md para las comprobaciones actuales. Conserva los contratos y referencias R. Publica el contenido de esta carpeta como raíz del repositorio. Los commits y la publicación corresponden al propietario.
