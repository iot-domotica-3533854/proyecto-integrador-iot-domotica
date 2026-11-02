# Carpeta `.github`

Configuración que GitHub interpreta automáticamente. Los equipos no necesitan modificarla.

| Archivo / carpeta | Función |
|---|---|
| `ISSUE_TEMPLATE/` | Formularios para crear Issues: tarea, incidencia, entrega de hito y transferencia. |
| `pull_request_template.md` | Lista de verificación que aparece al abrir un Pull Request. |
| `workflows/verificacion.yml` | Verificación automática en cada push y PR: secretos, archivos pesados y estructura mínima. |
| `labels.yml` | Catálogo de etiquetas del proyecto (lo aplica `scripts/configurar_github.sh`). |
| `CODEOWNERS` | Revisores obligatorios por carpeta. Editar con los usuarios reales antes de activar la protección de `main`. |
