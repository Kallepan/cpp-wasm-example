import { DOCUMENT } from '@angular/common';
import { inject, Injectable } from '@angular/core';

export interface EmscriptenModule {
  // cwrap is a function that creates a JavaScript wrapper for a C function
  cwrap(
    funcName: string,
    returnType: string,
    argsTypes: string[]
  ): (...args: unknown[]) => unknown;
  _malloc(size: number): number;
  _free(ptr: number): void;
  getValue(ptr: number, type: string): unknown;
}

declare const Module: EmscriptenModule;

@Injectable({
  providedIn: 'root'
})
export class WasmService {
  private readonly _document = inject(DOCUMENT);
  _module?: EmscriptenModule;

  async loadWasmModule(): Promise<void> {
    // Prevent loading the module multiple times
    if (this._module) {
      return;
    }

    try {
      const res = await this.loadScript("cpp/webassembly.js");
      if (!res) {
        return;
      }

      this._module = Module;
    } catch (error) {
      console.error("An error occurred while loading the WebAssembly module:", error);
    }
  }

  private async loadScript(src: string): Promise<boolean> {
    return new Promise<boolean>((resolve, reject) => {
      const script = this._document.createElement('script');
      script.src = src;
      script.onload = () => resolve(true);
      script.onerror = (error) => reject(error);
      this._document.body.appendChild(script);
    });
  }

}
