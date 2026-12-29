import 'package:flutter/material.dart';
import 'package:google_fonts/google_fonts.dart';

class H24Colors {
  H24Colors._();

  static const Color primaryRed = Color(0xFFE9362B);
  static const Color darkRed = Color(0xFFC91912);
  static const Color brandBlue = Color(0xFF2454B8);
  static const Color white = Color(0xFFFFFFFF);
  static const Color canvasLight = Color(0xFFF6F7F9);
  static const Color surfaceAltLight = Color(0xFFEEF2F7);
  static const Color textPrimaryLight = Color(0xFF171717);
  static const Color textSecondaryLight = Color(0xFF737373);
  static const Color borderLight = Color(0xFFE5E7EB);

  static const Color canvasDark = Color(0xFF0F1115);
  static const Color surfaceDark = Color(0xFF181B22);
  static const Color surfaceAltDark = Color(0xFF222733);
  static const Color textPrimaryDark = Color(0xFFF3F4F6);
  static const Color textSecondaryDark = Color(0xFF9CA3AF);
  static const Color borderDark = Color(0xFF2A303C);

  static const Color success = Color(0xFF15803D);
  static const Color warning = Color(0xFFB45309);
}

class H24Theme {
  H24Theme._();

  static TextTheme _buildTextTheme(Brightness brightness, bool isHindi) {
    final base = brightness == Brightness.light
        ? ThemeData.light().textTheme
        : ThemeData.dark().textTheme;
    final primary = brightness == Brightness.light
        ? H24Colors.textPrimaryLight
        : H24Colors.textPrimaryDark;
    final secondary = brightness == Brightness.light
        ? H24Colors.textSecondaryLight
        : H24Colors.textSecondaryDark;

    final themed = isHindi
        ? GoogleFonts.notoSansDevanagariTextTheme(base)
        : GoogleFonts.plusJakartaSansTextTheme(base);

    return themed.copyWith(
      headlineSmall: themed.headlineSmall?.copyWith(
        fontSize: 21,
        fontWeight: FontWeight.w800,
        height: isHindi ? 1.38 : 1.28,
        color: primary,
      ),
      titleLarge: themed.titleLarge?.copyWith(
        fontSize: 18,
        fontWeight: FontWeight.w700,
        height: isHindi ? 1.40 : 1.30,
        color: primary,
      ),
      titleMedium: themed.titleMedium?.copyWith(
        fontSize: 15.5,
        fontWeight: FontWeight.w600,
        height: isHindi ? 1.45 : 1.35,
        color: primary,
      ),
      bodyLarge: themed.bodyLarge?.copyWith(
        fontSize: 16,
        height: isHindi ? 1.65 : 1.55,
        color: primary,
      ),
      bodyMedium: themed.bodyMedium?.copyWith(
        fontSize: 14,
        height: isHindi ? 1.52 : 1.45,
        color: primary,
      ),
      bodySmall: themed.bodySmall?.copyWith(
        fontSize: 12,
        color: secondary,
      ),
    );
  }

  static ThemeData light({bool isHindi = true}) {
    return ThemeData(
      useMaterial3: true,
      brightness: Brightness.light,
      colorScheme: const ColorScheme.light(
        primary: H24Colors.primaryRed,
        secondary: H24Colors.brandBlue,
        surface: H24Colors.white,
        onPrimary: H24Colors.white,
        onSurface: H24Colors.textPrimaryLight,
      ),
      scaffoldBackgroundColor: H24Colors.canvasLight,
      cardColor: H24Colors.white,
      dividerColor: H24Colors.borderLight,
      textTheme: _buildTextTheme(Brightness.light, isHindi),
      appBarTheme: const AppBarTheme(
        backgroundColor: H24Colors.white,
        foregroundColor: H24Colors.textPrimaryLight,
        elevation: 0,
        scrolledUnderElevation: 0,
        centerTitle: true,
      ),
    );
  }

  static ThemeData dark({bool isHindi = true}) {
    return ThemeData(
      useMaterial3: true,
      brightness: Brightness.dark,
      colorScheme: const ColorScheme.dark(
        primary: Color(0xFFF0483E),
        secondary: Color(0xFF5B8DEF),
        surface: H24Colors.surfaceDark,
        onPrimary: H24Colors.white,
        onSurface: H24Colors.textPrimaryDark,
      ),
      scaffoldBackgroundColor: H24Colors.canvasDark,
      cardColor: H24Colors.surfaceDark,
      dividerColor: H24Colors.borderDark,
      textTheme: _buildTextTheme(Brightness.dark, isHindi),
      appBarTheme: const AppBarTheme(
        backgroundColor: H24Colors.surfaceDark,
        foregroundColor: H24Colors.textPrimaryDark,
        elevation: 0,
        scrolledUnderElevation: 0,
        centerTitle: true,
      ),
    );
  }
}
