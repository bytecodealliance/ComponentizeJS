import { readFile } from 'node:fs/promises';
import { Script } from 'node:vm';
import { expect, test } from 'vitest';

import { createSplicer } from '../src/splicer.js';
import {
  DEBUG_TEST_ENABLED,
  NIGHTMONKEY_TEST_ENABLED,
  WEVAL_TEST_ENABLED,
} from './util.js';

test('freestanding async WIT functions at world and interface scope', async () => {
  const wit = `
    package test:async-wit;
    interface host { wait: async func(x: u32) -> u32; }
    interface app { run: async func(x: u32) -> u32; }
    world example {
      import host;
      import read: async func(x: u32) -> u32;
      export app;
      export echo: async func(x: u32) -> u32;
    }
  `;
  const engineName = WEVAL_TEST_ENABLED
    ? 'starlingmonkey_embedding_weval.wasm'
    : NIGHTMONKEY_TEST_ENABLED
    ? 'starlingmonkey_embedding_nightmonkey.wasm'
    : `starlingmonkey_embedding${DEBUG_TEST_ENABLED ? '.debug' : ''}.wasm`;
  const engine = await readFile(new URL(`../lib/${engineName}`, import.meta.url));
  const { splicer } = await createSplicer();
  const { jsBindings } = splicer.spliceBindings(
    engine, [], wit, undefined, undefined, false,
  );

  const imports = {};
  function increment(x) {
    if (x === 0) throw new Error('zero');
    return x + 1;
  }
  const context = {
    contentGlobal: { TextEncoder, TextDecoder },
    defineBuiltinModule(name, exports) {
      imports[name] = exports;
    },
    $bindings: [
      new WebAssembly.Memory({ initial: 1 }), null, null, increment, increment,
    ],
    $source_mod: {
      echo: async x => imports.read.default(x),
      app: { run: async x => imports['test:async-wit/host'].wait(x) },
    },
  };
  new Script(jsBindings).runInNewContext(context);
  context.bindExports('example.js');

  // Await alone would also accept a plain value from a synchronous wrapper.
  for (const fn of [imports.read.default, imports['test:async-wit/host'].wait]) {
    await expect(fn(41)).resolves.toBe(42);
    await expect(fn(0)).rejects.toThrow('zero');
  }
  await expect(context.export_echo(1)).resolves.toBe(2);
  await expect(context.export_app$run(2)).resolves.toBe(3);
});
