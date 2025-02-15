import { Component, inject, OnInit } from '@angular/core';
import { RouterOutlet } from '@angular/router';
import { WasmService } from '../services/wasm.service';

@Component({
  selector: 'app-root',
  imports: [RouterOutlet],
  templateUrl: './app.component.html',
  styleUrl: './app.component.scss'
})
export class AppComponent implements OnInit {
  readonly mapSize = 100;
  private readonly offSet = 1;
  map: Array<Array<string>> = [];
  private readonly _wasmService = inject(WasmService);

  private _simulateUniverse = () => 0;

  async  ngOnInit(): Promise<void> {
    await this._wasmService.loadWasmModule();
    console.log(this._wasmService._module);

    this._simulateUniverse = this._wasmService._module?.cwrap(
      'simulate_universe',
      'number',
      [],
    ) as () => number;

    this.map = new Array(this.mapSize).fill(0).map(() => new Array(this.mapSize).fill('O')); 

  }

  clickButton(): void {
    this._wasmService._module?.cwrap(
      'simple_button_press',
      'void',
      [],
    )
  }

  simulateUniverse(): void {
    // debug
    console.log(this._wasmService._module)

    const ptr = this._simulateUniverse();

    console.log(this._wasmService._module?.getValue(ptr + 0 * this.offSet, 'i8'));
    console.log(this._wasmService._module?.getValue(ptr + 1 * this.offSet, 'i8'));
    console.log(this._wasmService._module?.getValue(ptr + 2 * this.offSet, 'i8'));
  }
}
