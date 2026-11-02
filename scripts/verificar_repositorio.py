#!/usr/bin/env python3
"""Verificación del repositorio del proyecto integrador IoT y domótica.

Comprueba:
  1. Que no existan archivos de secretos (secrets.h, secrets.yaml, .env, passwd, claves).
  2. Que los archivos de configuración y código no contengan contraseñas evidentes.
  3. Que ningún archivo supere los límites de tamaño acordados.
  4. Que existan las carpetas y README obligatorios.

Uso:  python3 scripts/verificar_repositorio.py
Sale con código 1 si encuentra errores (bloquea el Pull Request en GitHub Actions).
"""
import os
import re
import sys

RAIZ = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
IGNORAR_DIRS = {".git", ".pio", "node_modules", "__pycache__", "ha-config", "data", "log"}

ARCHIVOS_PROHIBIDOS = re.compile(
    r"(^secrets\.(h|yaml|yml|json)$|^\.env$|^passwd$|\.pem$|\.key$|\.p12$)", re.I)
EXTENSIONES_CODIGO = {".h", ".hpp", ".c", ".cpp", ".ino", ".yaml", ".yml", ".conf",
                      ".json", ".ini", ".py", ".sh", ".txt", ".env"}
PATRON_SECRETO = re.compile(
    r"""(password|passwd|contrasena|contraseña|pass|token|api_key|apikey|secret)\s*[:=]\s*["']?([^"'\s#,;)]+)""",
    re.I)
VALORES_PERMITIDOS = re.compile(
    r"^(!secret|<.*>|\$\{.*\}|CAMBIAR.*|TU_.*|xxx+|\*+|\"\"|''|null|none|true|false|"
    r"MQTT_PASS|WIFI_PASS.*|MQTT_PASSWORD|secrets?\..*|os\.environ.*|\$.*|re\.I|var\(.*\)|valor|value_json.*)$",
    re.I)
LIMITE_AVISO_MB = 10
LIMITE_ERROR_MB = 50

OBLIGATORIOS = [
    "README.md", "CONTRIBUTING.md", "SECURITY.md", "docs/00_guia_general.md",
    "integracion/README.md", "integracion/mqtt/contrato-topicos.md",
    "plantillas/README.md", "evaluacion/README.md", "equipos/README.md",
]
NODOS = ["nodo-01-ambiental", "nodo-02-acceso-rfid", "nodo-03-cargas-corriente",
         "nodo-04-riego-caudal", "nodo-05-seguridad"]
for n in NODOS:
    for sub in ["README.md", "actividades.md", "bitacora.md", "criterios-aceptacion.md",
                "firmware/README.md", "hardware/README.md", "pruebas/README.md",
                "evidencias/README.md", "transferencia/README.md"]:
        OBLIGATORIOS.append(f"nodos/{n}/{sub}")
for i in range(1, 6):
    OBLIGATORIOS.append(f"equipos/equipo-{i:02d}/README.md")


def recorrer():
    for base, dirs, files in os.walk(RAIZ):
        dirs[:] = [d for d in dirs if d not in IGNORAR_DIRS]
        for f in files:
            yield os.path.join(base, f)


def main():
    errores, avisos = [], []
    for ruta in recorrer():
        rel = os.path.relpath(ruta, RAIZ).replace(os.sep, "/")
        nombre = os.path.basename(ruta)
        if rel.startswith("scripts/verificar_repositorio.py"):
            continue
        if ARCHIVOS_PROHIBIDOS.search(nombre) and ".example" not in nombre:
            errores.append(f"Archivo de secretos versionado: {rel}")
        tam_mb = os.path.getsize(ruta) / (1024 * 1024)
        if tam_mb > LIMITE_ERROR_MB:
            errores.append(f"Archivo de {tam_mb:.1f} MB supera {LIMITE_ERROR_MB} MB: {rel}")
        elif tam_mb > LIMITE_AVISO_MB:
            avisos.append(f"Archivo de {tam_mb:.1f} MB (recomendado < {LIMITE_AVISO_MB} MB): {rel}")
        ext = os.path.splitext(nombre)[1].lower()
        if ext in EXTENSIONES_CODIGO and ".example" not in nombre:
            try:
                with open(ruta, encoding="utf-8", errors="ignore") as fh:
                    for num, linea in enumerate(fh, 1):
                        if linea.lstrip().startswith(("#", "//", "*")):
                            continue
                        for m in PATRON_SECRETO.finditer(linea):
                            valor = m.group(2).strip()
                            if not VALORES_PERMITIDOS.match(valor) and len(valor) >= 4:
                                errores.append(f"Posible secreto en {rel}:{num} -> {m.group(1)}=…")
            except OSError:
                pass
    for req in OBLIGATORIOS:
        if not os.path.exists(os.path.join(RAIZ, req)):
            errores.append(f"Falta archivo obligatorio: {req}")

    for a in avisos:
        print(f"AVISO  {a}")
    for e in errores:
        print(f"ERROR  {e}")
    if errores:
        print(f"\n{len(errores)} error(es). Corrija antes de integrar en main.")
        sys.exit(1)
    print(f"Verificación correcta ({len(avisos)} aviso(s)).")


if __name__ == "__main__":
    main()
