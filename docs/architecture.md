# Software Architecture

## Layered Structure

The project is divided into 10 top-level directories, with dependencies pointing from the application layer to the platform layer:

```text
app/        application flow, key actions, power policy
  ├── display/    canvas, font, three pages, UI state
  ├── measure/    filtering, creep, zero tracking, history, and measurement engine
  ├── link/       protocol encoding/decoding, serial link
  ├── config/     parameter structures and Flash access
