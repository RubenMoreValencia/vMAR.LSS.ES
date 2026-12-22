.validar_columnas_ds <- function(x, columnas, nombre) {
  faltantes <- setdiff(columnas, names(x))
  errores <- character(0)
  if (length(faltantes) > 0) {
    errores <- c(errores, paste0("Columnas faltantes en ", nombre, ": ", paste(faltantes, collapse = ", ")))
  }
  errores
}

.validar_no_vacio_ds <- function(x, cols) {
  errores <- character(0)
  for (cc in intersect(cols, names(x))) {
    if (any(is.na(x[[cc]]) | trimws(as.character(x[[cc]])) == "")) {
      errores <- c(errores, paste0("Valores vacios en columna: ", cc))
    }
  }
  errores
}

.validar_unicos_ds <- function(x, col) {
  if (!col %in% names(x)) return(paste0("No existe columna unica esperada: ", col))
  if (anyDuplicated(x[[col]]) > 0) return(paste0("Identificadores duplicados en: ", col))
  character(0)
}

.resultado_validacion_ds <- function(errores) {
  list(
    ok = length(errores) == 0,
    n_errores = length(errores),
    errores = errores
  )
}

#' Validar estructura del diccionario lexico
#' @export
validar_lexico_ds <- function(lexico = cargar_lexico_ds()) {
  columnas <- c("id_palabra", "palabra", "lema", "categoria_gramatical", "subcategoria",
                "validez", "registro", "fuente_base", "confianza", "peso_semantico",
                "peso_funcional", "procesar_como_stopword", "observacion")
  errores <- c(
    .validar_columnas_ds(lexico, columnas, "lexico"),
    .validar_unicos_ds(lexico, "id_palabra"),
    .validar_no_vacio_ds(lexico, c("id_palabra", "palabra", "lema", "categoria_gramatical"))
  )
  if ("categoria_gramatical" %in% names(lexico)) {
    bad <- setdiff(unique(lexico$categoria_gramatical), categorias_gramaticales_ds())
    if (length(bad) > 0) errores <- c(errores, paste("Categorias gramaticales no admitidas:", paste(bad, collapse = ", ")))
  }
  if ("confianza" %in% names(lexico)) {
    bad <- setdiff(unique(lexico$confianza), .confianza_ds())
    if (length(bad) > 0) errores <- c(errores, paste("Confianzas no admitidas:", paste(bad, collapse = ", ")))
  }
  if ("procesar_como_stopword" %in% names(lexico)) {
    bad <- setdiff(unique(lexico$procesar_como_stopword), .stopword_ds())
    if (length(bad) > 0) errores <- c(errores, paste("Valores stopword no admitidos:", paste(bad, collapse = ", ")))
  }
  .resultado_validacion_ds(errores)
}

#' Validar estructura del diccionario semantico
#' @export
validar_semantico_ds <- function(semantico = cargar_semantico_ds()) {
  columnas <- c("id_palabra", "lema", "tipo_semantico", "dominio", "polaridad",
                "emocion_asociada", "intensidad", "relacion_semantica", "confianza")
  errores <- c(
    .validar_columnas_ds(semantico, columnas, "semantico"),
    .validar_unicos_ds(semantico, "id_palabra"),
    .validar_no_vacio_ds(semantico, c("id_palabra", "lema", "tipo_semantico", "dominio"))
  )
  if ("tipo_semantico" %in% names(semantico)) {
    bad <- setdiff(unique(semantico$tipo_semantico), tipos_semanticos_ds())
    if (length(bad) > 0) errores <- c(errores, paste("Tipos semanticos no admitidos:", paste(bad, collapse = ", ")))
  }
  .resultado_validacion_ds(errores)
}

#' Validar estructura del diccionario funcional
#' @export
validar_funcional_ds <- function(funcional = cargar_funcional_ds()) {
  columnas <- c("id_palabra", "lema", "rol_funcional", "tipo_dinamico", "stock_asociado",
                "flujo_asociado", "nivel_trazabilidad", "observacion")
  errores <- c(
    .validar_columnas_ds(funcional, columnas, "funcional"),
    .validar_unicos_ds(funcional, "id_palabra"),
    .validar_no_vacio_ds(funcional, c("id_palabra", "lema", "rol_funcional"))
  )
  if ("rol_funcional" %in% names(funcional)) {
    bad <- setdiff(unique(funcional$rol_funcional), roles_funcionales_ds())
    if (length(bad) > 0) errores <- c(errores, paste("Roles funcionales no admitidos:", paste(bad, collapse = ", ")))
  }
  .resultado_validacion_ds(errores)
}

#' Validar estructura del diccionario de preguntas
#' @export
validar_preguntas_ds <- function(preguntas = cargar_preguntas_ds()) {
  columnas <- c("id_pregunta", "patron_pregunta", "intencion", "modulo_activado",
                "tipo_respuesta", "requiere_evidencia", "nivel_dificultad")
  errores <- c(
    .validar_columnas_ds(preguntas, columnas, "preguntas"),
    .validar_unicos_ds(preguntas, "id_pregunta"),
    .validar_no_vacio_ds(preguntas, c("id_pregunta", "patron_pregunta", "intencion"))
  )
  if ("intencion" %in% names(preguntas)) {
    bad <- setdiff(unique(preguntas$intencion), intenciones_pregunta_ds())
    if (length(bad) > 0) errores <- c(errores, paste("Intenciones no admitidas:", paste(bad, collapse = ", ")))
  }
  .resultado_validacion_ds(errores)
}


#' Validar estructura del diccionario de variantes lexicas
#' @export
validar_variantes_ds <- function(variantes = cargar_variantes_ds()) {
  columnas <- c("id_variante", "forma", "lema", "id_palabra", "tipo_variante",
                "categoria_gramatical", "regla", "confianza", "observacion")
  errores <- c(
    .validar_columnas_ds(variantes, columnas, "variantes"),
    .validar_unicos_ds(variantes, "id_variante"),
    .validar_no_vacio_ds(variantes, c("id_variante", "forma", "lema", "id_palabra", "tipo_variante"))
  )
  if ("categoria_gramatical" %in% names(variantes)) {
    bad <- setdiff(unique(variantes$categoria_gramatical), categorias_gramaticales_ds())
    if (length(bad) > 0) errores <- c(errores, paste("Categorias gramaticales no admitidas en variantes:", paste(bad, collapse = ", ")))
  }
  if ("confianza" %in% names(variantes)) {
    bad <- setdiff(unique(variantes$confianza), .confianza_ds())
    if (length(bad) > 0) errores <- c(errores, paste("Confianzas no admitidas en variantes:", paste(bad, collapse = ", ")))
  }
  .resultado_validacion_ds(errores)
}

#' Validar todos los diccionarios DSNeuralRNAS
#' @export
validar_diccionarios_ds <- function(diccionarios = cargar_diccionarios_ds()) {
  res <- list(
    lexico = validar_lexico_ds(diccionarios$lexico),
    semantico = validar_semantico_ds(diccionarios$semantico),
    funcional = validar_funcional_ds(diccionarios$funcional),
    preguntas = validar_preguntas_ds(diccionarios$preguntas),
    variantes = if (!is.null(diccionarios$variantes)) validar_variantes_ds(diccionarios$variantes) else list(ok = TRUE, n_errores = 0, errores = character(0))
  )
  res$ok_global <- all(vapply(res, function(z) isTRUE(z$ok), logical(1)))
  res
}
