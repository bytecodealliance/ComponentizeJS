import { strictEqual } from 'node:assert';
import { generateKeyPairSync, sign } from 'node:crypto';

const data = 'componentize-js';
const rsa = generateKeyPairSync('rsa', { modulusLength: 2048 });
const ec = generateKeyPairSync('ec', { namedCurve: 'P-256' });
const rsaSig = sign('sha256', Buffer.from(data), rsa.privateKey);
const ecSig = sign('sha256', Buffer.from(data), {
  key: ec.privateKey,
  dsaEncoding: 'ieee-p1363',
});

export const source = `
  const b64 = (s) => Uint8Array.from(atob(s), (c) => c.charCodeAt(0));
  const data = new TextEncoder().encode('${data}');
  async function verify(jwk, sig, importAlg, verifyAlg) {
    const key = await crypto.subtle.importKey('jwk', jwk, importAlg, false, ['verify']);
    return key.type + ' ' + await crypto.subtle.verify(verifyAlg, key, b64(sig), data);
  }
  export async function run () {
    const rsaAlg = { name: 'RSASSA-PKCS1-v1_5', hash: 'SHA-256' };
    console.log(await verify(${JSON.stringify(rsa.publicKey.export({ format: 'jwk' }))}, '${rsaSig.toString('base64')}', rsaAlg, rsaAlg));
    console.log(await verify(${JSON.stringify(ec.publicKey.export({ format: 'jwk' }))}, '${ecSig.toString('base64')}', { name: 'ECDSA', namedCurve: 'P-256' }, { name: 'ECDSA', hash: 'SHA-256' }));
  }
`;

export async function test(run) {
  const { stdout, stderr } = await run();
  strictEqual(stderr, '');
  strictEqual(stdout, 'public true\npublic true\n');
}
