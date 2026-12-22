# Run in the vMAR.LSS.ES project root after building build-h03.
root <- normalizePath(".", mustWork = TRUE)
cli <- file.path(root, "build-h03", "lss_es_validate")
if (!file.exists(cli)) stop("Compile build-h03 before running the R oracle")
data_dir <- file.path(root, "resources", "es")
files <- sort(list.files(data_dir, pattern = "\\.csv$", full.names = TRUE))
stopifnot(length(files) == 5L)
read_resource <- function(path) {
  read.csv(path, encoding = "UTF-8", check.names = FALSE,
           colClasses = "character", na.strings = character(),
           stringsAsFactors = FALSE, fileEncoding = "UTF-8")
}
tables <- lapply(files, read_resource)
source("reference/00_catalogos.R", encoding = "UTF-8")
source("reference/05_validacion_diccionarios.R", encoding = "UTF-8")
names(tables) <- c("lexico", "semantico", "funcional", "preguntas", "variantes")
validation <- validar_diccionarios_ds(tables)
stopifnot(isTRUE(validation$ok_global))
lex <- tables$lexico
for (t in c("semantico", "funcional", "variantes")) {
  pos <- match(tables[[t]]$id_palabra, lex$id_palabra)
  stopifnot(!anyNA(pos), identical(tables[[t]]$lema, lex$lema[pos]))
}
stopifnot(!anyDuplicated(lex$id_palabra))
for (i in seq_along(files)) {
  dest <- tempfile(fileext = ".csv")
  status <- system2(cli, c(shQuote(data_dir), "--dump", as.character(i - 1L)),
                    stdout = dest)
  if (status != 0L) stop("Native export failed")
  native <- read_resource(dest)
  unlink(dest)
  stopifnot(identical(native, tables[[i]]))
}
cat("LSS-H03 R original validators PASS; C–R CSV parity PASS:",
    paste(vapply(tables, nrow, integer(1)), collapse = "/"), "\n")
