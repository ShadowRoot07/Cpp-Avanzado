from textual.app import App, ComposeResult
from textual.widgets import Header, Footer, Static, Label, ProgressBar
from textual.containers import Container, Vertical
import shadow_core # Tu nucleo de C++
import asyncio

class GrimorioDisplay(Static):
    """Un widget personalizado para mostrar la info del hardware."""
    def on_mount(self) -> None:
        # Usamos tu funcion de C++ para la identidad
        info = shadow_core.obtener_info_cpu()
        self.update(f"[bold green]IDENTIDAD DETECTADA:[/bold green]\n[cyan]{info}[/cyan]")

class ShadowApp(App):
    """La aplicacion principal del SHADOW_GRIMORIO."""
    
    CSS = """
    Screen {
        background: #000b00;
    }
    #main-container {
        border: double green;
        padding: 1;
        margin: 1;
    }
    Label {
        color: #00ff00;
        text-align: center;
        width: 100%;
    }
    """
    
    BINDINGS = [("q", "quit", "Salir"), ("i", "invocar", "Invocar Ritual")]

    def compose(self) -> ComposeResult:
        yield Header(show_clock=True)
        with Container(id="main-container"):
            yield Label(">>> SHADOW_GRIMORIO v1.0 <<<", id="title")
            yield GrimorioDisplay()
            yield Vertical(id="process-area")
            yield ProgressBar(total=100, show_eta=False, id="pbar")
        yield Footer()

    async def action_invocar(self) -> None:
        """Ritual de animacion usando el motor de C++."""
        pbar = self.query_one("#pbar")
        status = self.query_one("#title")
        
        status.update("[bold purple]INVOCANDO AGENTES...[/bold purple]")
        
        # Simulamos una tarea pesada que ya aprendiste en C++
        for i in range(101):
            await asyncio.sleep(0.02)
            pbar.progress = i
            
        status.update("[bold green]RITUAL COMPLETADO CON EXITO[/bold green]")

if __name__ == "__main__":
    app = ShadowApp()
    app.run()

