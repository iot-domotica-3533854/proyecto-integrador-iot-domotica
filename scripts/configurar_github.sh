#!/usr/bin/env bash
# ------------------------------------------------------------------
# Configura etiquetas e hitos (milestones) del proyecto en GitHub.
# Requisitos: GitHub CLI (https://cli.github.com) autenticado con `gh auth login`.
# Uso: bash scripts/configurar_github.sh [usuario/repositorio]
# ------------------------------------------------------------------
set -euo pipefail

REPO="${1:-$(gh repo view --json nameWithOwner -q .nameWithOwner)}"
echo "Configurando el repositorio: $REPO"

crear_etiqueta() {
  gh label create "$1" --color "$2" --description "$3" --repo "$REPO" --force >/dev/null \
    && echo "  etiqueta: $1"
}

crear_hito() {
  if gh api "repos/$REPO/milestones?state=all&per_page=100" -q '.[].title' | grep -Fxq "$1"; then
    echo "  hito ya existe: $1"
  else
    gh api "repos/$REPO/milestones" -f title="$1" -f description="$2" >/dev/null \
      && echo "  hito: $1"
  fi
}

echo "Etiquetas..."
crear_etiqueta "tarea" "1D76DB" "Trabajo planificado de una fase"
crear_etiqueta "incidencia" "D93F0B" "Fallo con diagnóstico y corrección"
crear_etiqueta "hardware" "5319E7" "Esquemas, conexiones, alimentación, montaje"
crear_etiqueta "firmware" "0E8A16" "Código de los ESP32"
crear_etiqueta "mqtt" "006B75" "Tópicos, mensajes, broker"
crear_etiqueta "integracion" "0052CC" "Home Assistant, Docker, servidor"
crear_etiqueta "camara" "C5DEF5" "Cámara IP e integración de vídeo"
crear_etiqueta "evidencia" "FBCA04" "Entrega o revisión de evidencias"
crear_etiqueta "prueba" "BFD4F2" "Casos y resultados de prueba"
crear_etiqueta "documentacion" "C2E0C6" "README, manuales, guías"
crear_etiqueta "transferencia" "F9D0C4" "Transferencia entre equipos"
crear_etiqueta "seguridad" "B60205" "Riesgo eléctrico, secretos o privacidad"
crear_etiqueta "bloqueo" "000000" "Impide avanzar; requiere atención"
crear_etiqueta "requiere-revision" "E99695" "Pendiente de revisión docente"
crear_etiqueta "aprobado" "0E8A16" "Revisado y aprobado"
crear_etiqueta "equipo-01" "EDEDED" "Equipo 01"
crear_etiqueta "equipo-02" "EDEDED" "Equipo 02"
crear_etiqueta "equipo-03" "EDEDED" "Equipo 03"
crear_etiqueta "equipo-04" "EDEDED" "Equipo 04"
crear_etiqueta "equipo-05" "EDEDED" "Equipo 05"
crear_etiqueta "nodo-01" "D4C5F9" "Nodo 1 · Medición de variables ambientales"
crear_etiqueta "nodo-02" "D4C5F9" "Nodo 2 · Control de acceso RFID"
crear_etiqueta "nodo-03" "D4C5F9" "Nodo 3 · Control de cargas y medición de corriente"
crear_etiqueta "nodo-04" "D4C5F9" "Nodo 4 · Riego, humedad del suelo y caudal"
crear_etiqueta "nodo-05" "D4C5F9" "Nodo 5 · Seguridad, cámara IP y alarma"

echo "Hitos (milestones) de las seis fases..."
crear_hito "H1 · Fase 1: Inicio y especialización" "Ficha del entorno, roles, inventario, diagrama de bloques, fuentes técnicas y riesgos identificados."
crear_hito "H2 · Fase 2: Nodo especialista" "El nodo especialista supera las pruebas acordadas; se registran al menos un caso normal y uno anómalo."
crear_hito "H3 · Fase 3: Transferencia y replicación" "Registro de transferencia validado por el equipo receptor; cinco nodos con prueba local básica."
crear_hito "H4 · Fase 4: Servidor e integración" "Servidor accesible en la red local; mensajes MQTT y entidades de los cinco nodos; configuración sin secretos."
crear_hito "H5 · Fase 5: Contextualización y pruebas" "Matriz de pruebas ejecutada; fallos y correcciones registrados; panel y reglas demostrables."
crear_hito "H6 · Fase 6: Validación y entrega" "Lista de aceptación completa, expediente técnico reproducible y explicación individual de cada participante."

echo "Listo. Revise Issues > Labels y Issues > Milestones en GitHub."
echo "Opcional: asigne fechas a los hitos desde la interfaz web según el cronograma."
