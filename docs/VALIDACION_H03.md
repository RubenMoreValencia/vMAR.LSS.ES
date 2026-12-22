# Evidencia LSS-H03

## Fuente

Los cinco CSV son copias byte a byte de Lexico.DSNeuralRNAS 0.3.3.4 en el ZIP suministrado. manifest.json registra sus huellas SHA-256, tamaños, columnas y filas. El catálogo de valores admitidos procede de R/00_catalogos.R. La validación nativa comprueba las columnas requeridas de las reglas originales y añade referencias entre tablas y cobertura completa de las tablas semántica y funcional.

## Pruebas en el entorno de preparación

GCC 14.2, C2x y advertencias estrictas. El validador cargó 1018/1018/1018/60/278 filas. La prueba Python comparó todas las celdas exportadas por C con los CSV de entrada. Pasaron las pruebas negativas de encabezado, identificador duplicado, referencia ausente, UTF-8 inválido y comillas incompletas. Las cinco huellas SHA-256 coinciden.

## Pendiente local

CMake/CTest, RStudio y sanitizadores de macOS requieren ejecución en el equipo del investigador. El script R ejecuta los validadores originales y contrasta cada tabla exportada por C con read.csv. El oráculo R aún no se ha ejecutado en el entorno de preparación.

La verificación de integridad SHA-256 es una operación separada del cargador C. La estructura es válida para esta versión del recurso. La validez lingüística de cada etiqueta requiere evaluación adicional.
