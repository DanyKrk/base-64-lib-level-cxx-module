import { TurboModuleRegistry, type TurboModule } from 'react-native';

export interface Spec extends TurboModule {
  encode(input: string): string;
  decode(input: string): string;
}

export default TurboModuleRegistry.getEnforcing<Spec>('QuickBase64');
