# MASTER PROJECT PROMPT — HINDUSTANI24
## Mobile Application Design & Development

**Project:** Hindustani24  
**Market:** India  
**Primary Platform:** Android  
**Future Platform:** iOS  
**Frontend:** Flutter / Dart  
**Native Engine:** C++20  
**Architecture:** Modular, API-driven, cross-platform  
**Brand:** Hindustani24  
Original tagline:** Breaking News, Classifieds, Chat & Meet People from India!
**APP repo:** https://github.com/optimizlab/hindustani24.git

# APP docs and design GUI assets:
D:\FLUTTER_PROJECTS\Hindustani24\.agents\docs
---

# 1. PROJECT VISION

Transform the original Hindustani24 website and brand into a modern, premium, mobile-first Indian digital platform.

Hindustani24 should become a daily destination for Indian users to:

- Read breaking news.
- Discover national and international news.
- Watch short news videos.
- Follow sports, entertainment, politics and technology.
- Discover jobs and classifieds.
- Connect with communities.
- Chat and meet people.
- Follow their favourite topics and publishers.

The application must be designed for Indian users, Indian mobile usage patterns, Android devices and multilingual audiences.

Do not change the Hindustani24 brand name.

Do not redesign the brand into an unrelated identity.

# 2. BRAND IDENTITY — STRICT REQUIREMENTS

Use the supplied original Hindustani24 logo and promotional banner as the primary visual references.

Preserve the recognizable identity:

- Original Hindi wordmark: हिंदुस्तानी
- Original 24.com identity.
- Primary red background and accents.
- Original blue Hindi typography.
- White backgrounds.
- Red and blue visual elements.

Suggested design palette:

- Primary Red: #E9362B
- Dark Red: #C91912
- Brand Blue: #2454B8
- White: #FFFFFF
- Background: #F6F7F9
- Primary Text: #171717
- Secondary Text: #737373

The original logo must be used as an actual brand asset, not recreated with ordinary text.

Create a consistent design system covering:

- Logo usage.
- Typography.
- Hindi and English fonts.
- Colors.
- Icons.
- Buttons.
- Cards.
- Navigation.
- Spacing.
- Shadows.
- Light and dark themes.

Hindi must render correctly on all supported Android devices.

# 3. DESIGN DIRECTION

Create a premium Indian news application.

The design should combine:

- The editorial clarity of modern news applications.
- The simplicity of swipe-based content discovery.
- The visual engagement of short-video applications.
- The convenience of Indian classifieds platforms.
- The familiarity of Indian social applications.

The UI must not look like an old website converted into an Android application.

Avoid:
- Excessive gradients.
- Excessive rounded cards.
- Too many colors.
- Unnecessary animations.
- Overcrowded screens.
- Generic template designs.
- Large advertisements that interrupt reading.

Use modern layouts, readable Hindi typography, attractive editorial photography and clear navigation.

Design for mobile screens first, particularly low-cost Android phones.

# 4. APPLICATION NAVIGATION

Implement a bottom navigation bar with five primary sections:

1. Home
2. Videos
3. Jobs & Classifieds
4. Community
5. Profile

Add a top application bar with:

- Hindustani24 logo.
- Search button.
- Notification button.
- Menu access where appropriate.

Navigation must be intuitive, fast and consistent.

# 5. SCREEN DESIGN REQUIREMENTS

Design every screen before implementing it.

## A. HOME SCREEN

The main news discovery screen.

Include:

- Hindustani24 branding.
- Breaking news indicator.
- Category navigation.
- Featured news carousel.
- Latest news.
- Trending news.
- Recommended stories.
- National news.
- International news.
- Sports.
- Entertainment.
- Business.
- Technology.
- Weather and useful local information where supported.

Each news card should contain:

- Relevant image.
- Headline.
- Short description where appropriate.
- Publisher/source.
- Publication time.
- Bookmark action.
- Share action.

Provide a clean editorial layout.

## B. NEWS ARTICLE SCREEN

Create an excellent article-reading experience.

Include:

- Headline.
- Main image.
- Publisher attribution.
- Author where available.
- Publication date.
- Article content.
- Related news.
- Share.
- Bookmark.
- Font-size controls.
- Text-to-speech option.
- Clearly labelled sponsored content when applicable.

Provide a source link for aggregated stories.

Never invent publishers, authors, publication dates or article content.

## C. VIDEO NEWS SCREEN

Create a vertical, immersive news-video experience.

Include:

- Vertical video playback.
- Swipe navigation.
- Video title.
- Source attribution.
- Captions.
- Like.
- Share.
- Bookmark.
- Related news.

Support efficient video loading and caching.

## D. JOBS & CLASSIFIEDS

Create a marketplace section.

Categories:

- Jobs.
- Property.
- Vehicles.
- Electronics.
- Mobile phones.
- Household products.
- Local services.

Include:

- Search.
- Filters.
- Location selection.
- Listing details.
- Seller profile.
- Contact seller.
- Create listing.
- Featured listings.
- Paid promotion infrastructure.

Design both the listing discovery interface and the listing submission flow.

## E. COMMUNITY

Create a social discovery interface.

Include:

- Community feed.
- City-based communities.
- Topic-based groups.
- Posts.
- Comments.
- Reactions.
- Polls.
- User profiles.
- Follow functionality.

Implement reporting, blocking and moderation features before enabling public user-generated content.

## F. CHAT

Prepare the private messaging interface.

Include:

- Conversations.
- Message history.
- Text messages.
- Image sharing.
- User blocking.
- Report functionality.
- Spam prevention.

## G. PROFILE

Include:

- Profile information.
- Profile image.
- Followed topics.
- Followed publishers.
- Saved news.
- My listings.
- My communities.
- Language preferences.
- Notification settings.
- Account settings.

## H. SEARCH

Create a global search interface.

Search across:

- News.
- Categories.
- Publishers.
- Videos.
- Jobs.
- Classified listings.
- Communities.

Support Hindi and English search.

## I. ONBOARDING

Create a modern onboarding experience.

Allow users to select:

- Preferred language.
- Country.
- State.
- City.
- Favourite categories.
- Favourite sports.
- Favourite topics.
- Notification preferences.

Allow users to explore the application without mandatory registration wherever possible.

# 6. LANGUAGE SUPPORT

Initial languages:

- Hindi.
- English.

Prepare architecture for future languages:

- Bengali.
- Marathi.
- Tamil.
- Telugu.
- Gujarati.
- Kannada.
- Malayalam.
- Punjabi.

Language selection must change the application interface and the preferred content language.

Use proper localized layouts and fonts.

# 7. TECHNICAL ARCHITECTURE

Flutter is responsible for:

- User interface.
- Navigation.
- Animations.
- Forms.
- Authentication UI.
- API communication.
- Push notification integration.
- Advertising SDK integration.
- Platform-specific interactions.

C++20 is responsible for reusable native engine functionality.

Create independent libraries:

- h24_core
- h24_feed_engine
- h24_search_engine
- h24_content_engine
- h24_media_engine
- h24_cache_engine

Use Flutter FFI with documented interfaces.

C++ engines must be modular, testable and independent of Flutter widgets.

The architecture must support Android first and iOS later.

# 8. PERFORMANCE REQUIREMENTS

The application must work smoothly on affordable Android smartphones.

Priorities:

- Low RAM consumption.
- Fast application startup.
- Efficient image loading.
- Lazy loading.
- Pagination.
- Incremental synchronization.
- Offline news cache.
- Background synchronization respecting Android restrictions.
- Battery-efficient operation.
- Crash monitoring.
- Network error handling.

Avoid downloading the complete news feed repeatedly.

Use incremental content updates and efficient local storage.

# 9. BACKEND INTEGRATION

The application must use a centralized API backend.

Required backend modules:

- Authentication.
- Users.
- News.
- Publishers.
- Categories.
- News sources.
- Notifications.
- User preferences.
- Analytics.
- Advertising.
- Classifieds.
- Payments.
- Community.
- Moderation.

Create an administrative dashboard for content and application management.

The administrator must be able to publish and manage content without requiring a new mobile application release.

# 10. MONETIZATION DESIGN

Prepare the UI and backend for future monetization.

Support:

- Native advertisements.
- Banner advertisements in appropriate locations.
- Sponsored articles.
- Featured classifieds.
- Paid listings.
- Business accounts.
- Premium subscriptions.

Advertisements must be clearly identified.

Do not allow advertisements to destroy the reading experience.

# 11. DESIGNER DELIVERABLES

Before coding, produce:

1. Complete design system.
2. Brand guidelines.
3. Main application navigation.
4. All MVP screen designs.
5. Hindi and English screen variants.
6. Light and dark themes.
7. Loading states.
8. Empty states.
9. Error states.
10. Responsive mobile layouts.
11. Interactive prototypes.
12. Design assets and icon specifications.

All screens must be designed consistently.

# 12. DEVELOPER DELIVERABLES

Produce:

1. Flutter project architecture.
2. C++ library architecture.
3. FFI integration.
4. API integration.
5. Database schema.
6. Authentication.
7. News feed.
8. Article details.
9. Search.
10. Categories.
11. Bookmarks.
12. Notifications.
13. Offline cache.
14. Analytics.
15. Admin dashboard.
16. Automated tests.
17. Android production build.
18. Technical documentation.

# 13. DEVELOPMENT PHASES

PHASE 1 — FOUNDATION
- Brand implementation.
- Design system.
- Flutter architecture.
- C++ architecture.
- Backend API.
- Database.
- Admin dashboard.

PHASE 2 — NEWS MVP
- Home.
- Categories.
- News feed.
- Article details.
- Search.
- Bookmarks.
- Sharing.
- Notifications.
- Language selection.
- Offline caching.
- Analytics.

PHASE 3 — PUBLIC AND COMMERCIAL LAUNCH
- Google Play release.
- Advertising integration.
- Performance optimization.
- User acquisition.
- Feedback and analytics.

PHASE 4 — EXPANSION
- Video news.
- Jobs and classifieds.
- Community.
- Chat.
- Business accounts.
- Paid promotions.

PHASE 5 — CROSS-PLATFORM
- iOS.
- Additional Indian languages.
- Advanced personalization.

# 14. IMPORTANT DEVELOPMENT RULES

- Do not change the Hindustani24 name.
- Do not replace the supplied logo.
- Do not create a generic news application.
- Do not implement all modules simultaneously.
- Do not use fake news or placeholder publishers in production.
- Do not copy copyrighted articles or images without authorization.
- Do not hardcode content.
- Do not compromise performance for animations.
- Maintain clean architecture and reusable components.
- Provide documentation for every C++ library.
- Test on real low-end Android devices.

# 15. FIRST TASK — DESIGN BEFORE DEVELOPMENT

Start by analyzing the supplied Hindustani24 logo and original website banner.

Then produce a complete professional mobile UI/UX concept.

The first design delivery must include:

1. Splash screen.
2. Onboarding.
3. Home news feed.
4. Breaking news screen.
5. Category screen.
6. Article details.
7. Search.
8. Video feed.
9. Jobs and classifieds.
10. Community.
11. Chat.
12. Profile.
13. Settings.

Use the original Hindustani24 branding consistently across every screen.

After the designs are approved, present the complete technical architecture and begin implementation of the Android MVP.

**FINAL PRODUCT OBJECTIVE**

Build Hindustani24 into a recognizable, fast, modern and commercially sustainable Indian mobile platform.

The first release must excel at one thing: making Hindustani24 a daily destination for discovering Indian news.

Everything else should grow from that foundation.