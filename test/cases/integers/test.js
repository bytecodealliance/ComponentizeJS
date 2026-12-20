import { strictEqual, deepStrictEqual } from 'node:assert';

export function test (instance) {
  strictEqual(instance.integers.a1(5), undefined);
  strictEqual(instance.integers.r1(), 5);

  strictEqual(instance.integers.a2(-5), undefined);
  strictEqual(instance.integers.r2(), -5);

  strictEqual(instance.integers.a3(100), undefined);
  strictEqual(instance.integers.r3(), 100);

  strictEqual(instance.integers.a4(-100), undefined);
  strictEqual(instance.integers.r4(), -100);

  strictEqual(instance.integers.a5(5000), undefined);
  strictEqual(instance.integers.r5(), 5000);

  strictEqual(instance.integers.a6(-5000), undefined);
  strictEqual(instance.integers.r6(), -5000);

  strictEqual(instance.integers.a7(500000n), undefined);
  strictEqual(instance.integers.r7(), 500000n);

  strictEqual(instance.integers.a8(-500000n), undefined);
  strictEqual(instance.integers.r8(), -500000n);

  const boundaries = [
    ['a5', 'r5', [0, 2147483647, 2147483648, 4294967295]],
    ['a6', 'r6', [-2147483648, -1, 2147483647]],
    ['a7', 'r7', [0n, 9223372036854775808n, 18446744073709551615n]],
    ['a8', 'r8', [-9223372036854775808n, -1n, 9223372036854775807n]],
  ];
  for (const [a, r, values] of boundaries) {
    for (const x of values) {
      instance.integers[a](x);
      strictEqual(instance.integers[r](), x);
    }
  }

  // Guest-side view of s64 export args, import args and import returns.
  for (const x of [-9223372036854775808n, -1n, 9223372036854775807n]) {
    strictEqual(instance.integers.s64ToString(x), `${x} ${x} ${x}`);
  }

  // deepStrictEqual(instance.integers.pairRet(), [-999, 1]);
}
