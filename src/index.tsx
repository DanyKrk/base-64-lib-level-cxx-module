import NativeQuickBase64 from './NativeQuickBase64';

export function encode(input: string): string {
  return NativeQuickBase64.encode(input);
}

export function decode(input: string): string {
  return NativeQuickBase64.decode(input);
}
