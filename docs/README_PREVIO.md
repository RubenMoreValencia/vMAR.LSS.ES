# vMAR.LSS.ES

Recursos del español para la familia vMAR.LSS. Candidata LSS-H03 0.1.0-h03.

## Contenido

| Recurso original | Filas |
|---|---:|
| Léxico | 1018 |
| Semántico | 1018 |
| Funcional | 1018 |
| Preguntas | 60 |
| Variantes | 278 |

Los CSV de resources/es se conservan sin modificaciones desde Lexico.DSNeuralRNAS 0.3.3.4. manifest.json registra las huellas y la procedencia. Los archivos R de reference permiten reproducir las validaciones originales.

El cargador C lee las cinco tablas, valida UTF-8, estructura, identificadores, categorías y referencias. Las consultas por identificador están disponibles mediante resources.h. La lectura es transaccional y los valores devueltos pertenecen al bundle hasta su liberación.

Los archivos de expansión semántica y propuestas de curación no forman parte del conjunto base activo. Su integración corresponde a revisión controlada en el hito de expansión.

## Directorios locales

Ubicar este proyecto junto a vMAR.LSS H02

```text
vMAR_LSS_Proyecto/
  vMAR.LSS/
  vMAR.LSS.ES/
```

El CMake usa el código fuente local de vMAR.LSS cuando encuentra la carpeta hermana. También admite un prefijo instalado mediante CMAKE_PREFIX_PATH. VMAR_LSS_SOURCE_DIR permite indicar otra ubicación del repositorio oficial. No se descarga ni modifica ninguna dependencia automáticamente.

## CLion o terminal

Desde vMAR.LSS.ES

```sh
cmake -S . -B build-h03 -DCMAKE_BUILD_TYPE=Debug
cmake --build build-h03 --parallel
ctest --test-dir build-h03 --output-on-failure
./build-h03/lss_es_validate resources/es
```

Con Python 3 disponible, CTest incluye integridad SHA-256, regresión y prueba nativa. Sin Python se ejecuta la prueba nativa.

```sh
python3 scripts/verify_manifest.py .
```

## RStudio

Después de compilar

```r
setwd("/Users/rubenmorevalencia/Desktop/vMAR_LSS_Proyecto/vMAR.LSS.ES")
source("scripts/validar_H03.R", encoding = "UTF-8")
```

El script valida las tablas con las funciones R originales y compara todas las celdas con la exportación del lector C. La salida esperada contiene LSS-H03 R original validators PASS y C–R CSV parity PASS.

## Alcance

profile.json identifica el perfil de recursos. Los campos de procesamiento pendientes indican que los motores léxico y sintáctico aún se desarrollarán en sus hitos. La resolución contextual, la tokenización y el aprendizaje corresponden a LEX-H03 y siguientes.

La aceptación macOS y RStudio queda pendiente. La publicación y los commits de cada repositorio permanecen bajo control del investigador.
