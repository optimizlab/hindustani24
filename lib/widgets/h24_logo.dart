import 'package:flutter/material.dart';
import 'package:flutter_svg/flutter_svg.dart';
import '../theme/h24_theme.dart';

/// Official Hindustani24 capsule wordmark matching the supplied brand identity.
class H24PillLogo extends StatelessWidget {
  final bool large;

  const H24PillLogo({super.key, this.large = false});

  @override
  Widget build(BuildContext context) {
    return Container(
      padding: EdgeInsets.symmetric(
        horizontal: large ? 24 : 11,
        vertical: large ? 10 : 3,
      ),
      decoration: BoxDecoration(
        color: H24Colors.white,
        borderRadius: BorderRadius.circular(999),
        border: Border.all(
          color: H24Colors.primaryRed,
          width: large ? 3 : 2,
        ),
        boxShadow: const [
          BoxShadow(
            color: Color(0x14000000),
            blurRadius: 4,
            offset: Offset(0, 1),
          ),
        ],
      ),
      child: Column(
        mainAxisSize: MainAxisSize.min,
        crossAxisAlignment: CrossAxisAlignment.end,
        children: [
          Text(
            'हिंदुस्तानी',
            style: TextStyle(
              color: H24Colors.brandBlue,
              fontSize: large ? 34 : 15,
              fontWeight: FontWeight.w800,
              fontStyle: FontStyle.italic,
              height: 1.05,
            ),
          ),
          Transform.translate(
            offset: Offset(0, large ? -4 : -2),
            child: RichText(
              text: TextSpan(
                children: [
                  TextSpan(
                    text: '24',
                    style: TextStyle(
                      color: H24Colors.primaryRed,
                      fontSize: large ? 22 : 11,
                      fontWeight: FontWeight.w800,
                    ),
                  ),
                  TextSpan(
                    text: '.com',
                    style: TextStyle(
                      color: H24Colors.textPrimaryLight,
                      fontSize: large ? 14 : 8,
                      fontWeight: FontWeight.w700,
                    ),
                  ),
                ],
              ),
            ),
          ),
        ],
      ),
    );
  }
}

/// Renders an official 24x24 SVG icon from `assets/hindustani24/icons/`.
class H24SvgIcon extends StatelessWidget {
  final String name;
  final double size;
  final Color? color;

  const H24SvgIcon(
    this.name, {
    super.key,
    this.size = 22,
    this.color,
  });

  @override
  Widget build(BuildContext context) {
    final resolvedColor = color ?? IconTheme.of(context).color;
    return SvgPicture.asset(
      'assets/hindustani24/icons/$name.svg',
      width: size,
      height: size,
      colorFilter: resolvedColor != null
          ? ColorFilter.mode(resolvedColor, BlendMode.srcIn)
          : null,
    );
  }
}
