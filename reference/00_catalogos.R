#' Categorias gramaticales admitidas por Lexico.DSNeuralRNAS
#' @export
categorias_gramaticales_ds <- function() {
  c("sustantivo", "verbo", "adjetivo", "adverbio", "articulo",
    "determinante", "conector", "preposicion", "pronombre", "negacion",
    "interjeccion", "signo", "otro")
}

#' Tipos semanticos basicos admitidos
#' @export
tipos_semanticos_ds <- function() {
  c("naturaleza", "tiempo", "espacio", "accion", "movimiento", "emocion",
    "estado", "cognicion", "memoria", "percepcion", "relacion_social",
    "cambio", "transformacion", "control", "decision", "evaluacion",
    "aprendizaje", "metrica", "regimen", "conector_logico",
    "conector_temporal", "determinacion", "referencia", "negacion",
    "intensidad", "direccion", "causalidad", "contraste", "evidencia",
    "perturbacion", "otro")
}

#' Dominios semanticos admitidos
#' @export
dominios_semanticos_ds <- function() {
  c("general", "naturaleza", "temporalidad", "espacialidad", "afectivo",
    "cognitivo", "social", "dinamico", "control", "aprendizaje",
    "discursivo", "referencial", "pregunta", "otro")
}

#' Roles funcionales DSNeuralRNAS admitidos
#' @export
roles_funcionales_ds <- function() {
  c("stock_estado", "stock_afectivo", "stock_memoria", "stock_contexto",
    "flujo_accion", "flujo_transformacion", "flujo_memoria",
    "flujo_estado", "flujo_afectivo", "flujo_evidencial",
    "flujo_decision", "flujo_aprendizaje", "transicion_temporal",
    "operador_causal", "operador_contraste", "operador_adicion",
    "marcador_referencial", "modulador", "modulador_afectivo", "modulador_dinamico",
    "modulador_intensidad", "senal_dinamica", "inversor_semantico", "perturbacion",
    "control", "evidencia", "contexto", "regimen", "flujo_direccional",
    "acoplamiento_textual", "apertura_referencial", "sin_rol")
}

#' Intenciones basicas de pregunta admitidas
#' @export
intenciones_pregunta_ds <- function() {
  c("frecuencia", "lexico", "gramatical", "semantica", "emocion",
    "naturaleza", "accion", "tiempo", "transformacion", "dinamica",
    "dsneuralrnas", "evidencia", "resumen", "comparacion", "otro")
}

.pesos_ds <- function() c("alto", "medio", "bajo")
.confianza_ds <- function() c("alta", "media", "baja")
.stopword_ds <- function() c("si", "no", "parcial")
