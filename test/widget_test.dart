import 'package:flutter_test/flutter_test.dart';
import 'package:hindustani24/main.dart';
import 'package:hindustani24/services/h24_ffi_service.dart';

void main() {
  testWidgets('Hindustani24 splash renders official branding and advances', (WidgetTester tester) async {
    await tester.pumpWidget(const Hindustani24App());
    expect(find.text('हिंदुस्तानी'), findsOneWidget);
    expect(find.text('भारत की हर खबर सबसे पहले!'), findsOneWidget);

    // Advance past splash timer
    await tester.pump(const Duration(milliseconds: 1700));
    await tester.pumpAndSettle();

    expect(find.text('अपनी भाषा और शहर चुनें'), findsOneWidget);
  });

  test('H24FfiService detects Hindi and English and strips HTML', () {
    final ffi = H24FfiService.instance;
    expect(ffi.detectLanguage('संसद में आज अहम बहस'), 1);
    expect(ffi.detectLanguage('Parliament debate today'), 2);
    expect(ffi.stripHtml('<p>Hello <b>Hindustani24</b></p>'), 'Hello Hindustani24');
    expect(ffi.estimateReadingMinutes('One two three four', 2), 1);
  });
}
