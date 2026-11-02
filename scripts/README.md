# Scripts de apoyo

> Utilidades para configurar GitHub (etiquetas e hitos) y verificar el repositorio antes de cada push.

| Script | Uso | Quién lo ejecuta |
|---|---|---|
| `configurar_github.sh` | Crea en GitHub las etiquetas del proyecto y los seis hitos (milestones) H1–H6. Requiere GitHub CLI (`gh`) autenticado. | Instructor, una sola vez tras publicar |
| `verificar_repositorio.py` | Revisa localmente (y en GitHub Actions) que no haya secretos evidentes, archivos pesados ni carpetas obligatorias faltantes. | Todos, antes de cada push |

## Ejecución

```bash
# Linux, macOS o Git Bash en Windows, desde la raíz del repositorio
gh auth login                      # solo la primera vez
bash scripts/configurar_github.sh  # detecta el repositorio del remoto origin

python3 scripts/verificar_repositorio.py   # en Windows: py scripts/verificar_repositorio.py
```
