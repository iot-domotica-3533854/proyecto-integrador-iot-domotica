# Matriz de pruebas extremo a extremo

Equipo: ____ · Entorno: ____ · Fecha: ____ · Versiones (tags): ____

Agregue casos propios del entorno al final. Cada caso fallido se registra como Issue «Incidencia» y se vuelve a probar tras la corrección.

| ID | Nodo | Caso | Procedimiento | Resultado esperado | Obtenido | Pasa | Evidencia |
|---|---|---|---|---|---|---|---|
| E01 | ambiental | Lectura normal | Observar 5 min | Valores plausibles y actualizados en HA |  | [ ] |  |
| E02 | ambiental | Sensor desconectado | Retirar DHT11 | Evento de error; la entidad no muestra un valor falso |  | [ ] |  |
| E03 | acceso | Tag autorizado | Acercar tag de prueba A | Salida activa el tiempo configurado; evento en HA |  | [ ] |  |
| E04 | acceso | Tag no autorizado | Acercar tag de prueba B | Sin apertura; evento «denegado» y aviso |  | [ ] |  |
| E05 | cargas | Orden desde HA | Encender canal 1 desde el panel | Estado ON confirmado por el firmware; corriente coherente |  | [ ] |  |
| E06 | cargas | Pérdida de red | Apagar el broker 1 min | Carga en estado seguro definido; recuperación al volver |  | [ ] |  |
| E07 | riego | Riego automático | Suelo seco simulado | Válvula abre, volumen aumenta, cierra por umbral o tiempo máximo |  | [ ] |  |
| E08 | riego | Sin caudal | Válvula abierta sin agua | Modo «fallo» y válvula cerrada |  | [ ] |  |
| E09 | seguridad | Movimiento armado | Armar y pasar frente al PIR | Modo alarma, sirena temporizada, aviso en HA |  | [ ] |  |
| E10 | seguridad | Movimiento desarmado | Desarmar y pasar frente al PIR | Solo registro, sin sirena |  | [ ] |  |
| E11 | sistema | Reinicio del servidor | Reiniciar la Raspberry Pi | Servicios y nodos se recuperan sin intervención |  | [ ] |  |
| E12 | sistema | Nodo apagado | Desconectar un nodo | Entidades «no disponible» y aviso en menos de 2 min |  | [ ] |  |

## Casos propios del entorno

| ID | Nodo | Caso | Procedimiento | Resultado esperado | Obtenido | Pasa | Evidencia |
|---|---|---|---|---|---|---|---|
| X01 |  |  |  |  |  | [ ] |  |
