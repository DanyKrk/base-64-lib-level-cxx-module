import { useMemo, useState } from 'react';
import {
  ScrollView,
  StyleSheet,
  Text,
  TextInput,
  TouchableOpacity,
  View,
} from 'react-native';
import {
  SafeAreaProvider,
  SafeAreaView,
} from 'react-native-safe-area-context';
import { decode, encode } from 'react-native-quick-base64-mvp';

const FIXTURE_INPUT = 'hello';
const FIXTURE_EXPECTED = 'aGVsbG8=';

function runFixture(): string {
  try {
    const encoded = encode(FIXTURE_INPUT);
    const decoded = decode(encoded);
    const encodedOk =
      encoded === FIXTURE_EXPECTED ? 'OK' : `FAIL (got ${encoded})`;
    const decodedOk =
      decoded === FIXTURE_INPUT ? 'OK' : `FAIL (got ${decoded})`;
    return (
      `encode("${FIXTURE_INPUT}") -> "${encoded}" [${encodedOk}]\n` +
      `decode("${encoded}") -> "${decoded}" [${decodedOk}]`
    );
  } catch (e) {
    return `Fixture threw: ${(e as Error).message}`;
  }
}

export default function App() {
  const fixtureResult = useMemo(runFixture, []);
  const [encodeIn, setEncodeIn] = useState('hello world');
  const [encodeOut, setEncodeOut] = useState('');
  const [decodeIn, setDecodeIn] = useState('aGVsbG8gd29ybGQ=');
  const [decodeOut, setDecodeOut] = useState('');

  const handleEncode = () => {
    try {
      setEncodeOut(encode(encodeIn));
    } catch (e) {
      setEncodeOut(`Error: ${(e as Error).message}`);
    }
  };

  const handleDecode = () => {
    try {
      setDecodeOut(decode(decodeIn));
    } catch (e) {
      setDecodeOut(`Error: ${(e as Error).message}`);
    }
  };

  return (
    <SafeAreaProvider>
      <SafeAreaView style={styles.safe}>
        <ScrollView contentContainerStyle={styles.container}>
          <Text style={styles.title}>QuickBase64 MVP</Text>

          <View style={styles.card}>
            <Text style={styles.cardTitle}>Round-trip fixture</Text>
            <Text style={styles.mono}>{fixtureResult}</Text>
          </View>

          <View style={styles.card}>
            <Text style={styles.cardTitle}>encode(utf-8 → base64)</Text>
            <TextInput
              style={styles.input}
              value={encodeIn}
              onChangeText={setEncodeIn}
              autoCapitalize="none"
              autoCorrect={false}
              placeholder="enter text to encode"
            />
            <TouchableOpacity style={styles.button} onPress={handleEncode}>
              <Text style={styles.buttonText}>Encode</Text>
            </TouchableOpacity>
            <Text style={styles.mono}>{encodeOut}</Text>
          </View>

          <View style={styles.card}>
            <Text style={styles.cardTitle}>decode(base64 → utf-8)</Text>
            <TextInput
              style={styles.input}
              value={decodeIn}
              onChangeText={setDecodeIn}
              autoCapitalize="none"
              autoCorrect={false}
              placeholder="enter base64 to decode"
            />
            <TouchableOpacity style={styles.button} onPress={handleDecode}>
              <Text style={styles.buttonText}>Decode</Text>
            </TouchableOpacity>
            <Text style={styles.mono}>{decodeOut}</Text>
          </View>
        </ScrollView>
      </SafeAreaView>
    </SafeAreaProvider>
  );
}

const styles = StyleSheet.create({
  safe: {
    flex: 1,
    backgroundColor: '#f7f7f7',
  },
  container: {
    padding: 16,
    gap: 16,
  },
  title: {
    fontSize: 22,
    fontWeight: '600',
    textAlign: 'center',
  },
  card: {
    backgroundColor: 'white',
    borderRadius: 8,
    padding: 12,
    gap: 8,
  },
  cardTitle: {
    fontSize: 16,
    fontWeight: '600',
  },
  input: {
    borderWidth: 1,
    borderColor: '#ddd',
    borderRadius: 6,
    padding: 8,
    fontFamily: 'Menlo',
    fontSize: 14,
  },
  button: {
    backgroundColor: '#2a7',
    borderRadius: 6,
    paddingVertical: 10,
    alignItems: 'center',
  },
  buttonText: {
    color: 'white',
    fontWeight: '600',
  },
  mono: {
    fontFamily: 'Menlo',
    fontSize: 13,
  },
});
