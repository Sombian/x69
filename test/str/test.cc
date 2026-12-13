extern "C" int system(const char* str);
static int WindowsConsoleSubSystem {[]
{
	#ifdef _WIN32//__{UTF8}__);
	system("chcp 65001 > nul");
	#endif//WIN32//__{UTF8}__);

	return 0; // dummy? return
}()};

// #define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#ifndef DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN

using namespace x69;

int main() noexcept
{
	std::visit([&](const auto&& file)
	{
		std::cout << file;
	},
	*fileof("./test/str/utf8std.txt"));
}

#endif //CLOSE_CONFIG_IMPLEMENT_WITH_MAIN
#ifdef DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN

#include "doctest.h"

TEST_CASE("ASCII")
{
	x69::txt str {"마마마에는감동이있다"};

	CHECK(str.size() == str.length());
}

TEST_CASE("over?")
{
	x69::str str {"0123456789"};

	str[69] = U'?';

	CHECK(str == "0123456789");
}

TEST_CASE("SSO23")
{
	x69::str str {u8"abcdefghijklmnopqrstuvw"};

	str[10] = U'f';
	//                        ↓
	CHECK(str == u8"abcdefghijflmnopqrstuvw");
	CHECK(str.size() == 23);

	str[10] = U'é';
	//                        ↓
	CHECK(str == u8"abcdefghijélmnopqrstuvw");
	CHECK(str.size() == 24);

	str[10] = U'k';
	//                        ↓
	CHECK(str == u8"abcdefghijklmnopqrstuvw");
	CHECK(str.size() == 23);
}

TEST_CASE("range")
{
	x69::txt str {u8"0123456789"};

	using x69::use::N;

	CHECK(str[1] == U'1');
	CHECK(str[2] == U'2');
	CHECK(str[3] == U'3');

	CHECK(str.substr(2, N - 5) == u"234");
	CHECK(str.substr(2, N - 5) == U"234");

	CHECK(str.substr(0, N) == str);
	CHECK(str.substr(0, 5) != str);

	CHECK(str.substr(8, N - 5).size() == 0);
	CHECK(str.substr(5,     3).size() == 0);
}

TEST_CASE("split")
{
	x69::txt str {u8"티라미수"
	              u8"☆"
	              u8"치즈케잌"
	              u8"☆"
	              u8"말차라떼"};

	auto split {str.split(U'☆')};

	CHECK(split[0] == u"티라미수");
	CHECK(split[0] == U"티라미수");

	CHECK(split[1] == u"치즈케잌");
	CHECK(split[1] == U"치즈케잌");

	CHECK(split[2] == u"말차라떼");
	CHECK(split[2] == U"말차라떼");

	CHECK(str.match(U'라').size() == 2);
	CHECK(str.split(U'라').size() == 3);
}

TEST_CASE("search")
{
	x69::str str {u8"foo bar"};

	CHECK( str.ends_w(u"bar"));
	CHECK(!str.ends_w(U"foo"));

	CHECK( str.starts_w(u"foo"));
	CHECK(!str.starts_w(U"bar"));

	CHECK( str.contains(u"foo bar"));
	CHECK(!str.contains(U"foo baz"));
}

TEST_CASE("concat")
{
	x69::str8 foo {u8"foo"};
	x69::txt8 bar {u8"bar"};
	x69::str8 ___ {       };

	CHECK((foo + bar + ___) == u"foobar");
	CHECK((___ + foo + bar) == u"foobar");
	CHECK((foo + ___ + bar) == u"foobar");

	CHECK((('6' + foo) + '9') == u"6foo9");
	CHECK(('6' + (foo + '9')) == u"6foo9");
}

TEST_CASE("flush")
{
	x69::str foo {u8"foo"};
	x69::txt bar {u8"bar"};

	CHECK(x69::str8 {foo + bar} == u"foo"
	                               u"bar");
}

TEST_CASE("dangl")
{
	CHECK(x69::str {u8"lorem"}
	               +
	      x69::txt {u8"ipsum"} == u"lorem"
	                              u"ipsum");
}

TEST_CASE("alias")
{
	x69::str str {u8"우울계_𝕏친소 우울계_트친소"};

	str += str.substr(0, 15);

	CHECK(str == u"우울계_𝕏친소 우울계_트친소"
	             u"우울계_𝕏친소 우울계_트친소");
}

TEST_CASE("win_ltr")
{
	x69::str str {u8"Gör som vi Till denna melodi Så kom"};

	for (auto [sv, i] {str.it()}; sv[0 + i] != '\0'; ++i)
	{
		sv[0 + i] = U'💎'; // rvalue

		REQUIRE(sv[0 + i] == U'💎');
	}
}

TEST_CASE("win_rtl")
{
	x69::str str {u8"Gör som vi Till denna melodi Så kom"};

	using x69::use::N;

	for (auto [sv, i] {str.it()}; sv[N - i] != '\0'; ++i)
	{
		sv[N - i] = U'💎'; // rvalue

		REQUIRE(sv[N - i] == U'💎');
	}
}

TEST_CASE("str_ltr")
{
	x69::str str {u8"너는나를존중해야한다나는발롱도르5개와"};

	std::u32string stl;

	for (auto&& x : str /* forward-iterator */)
	{
		stl.push_back(static_cast<char32_t>(x));
	}

	CHECK(stl == U"너는나를존중해야한다나는발롱도르5개와");
}

TEST_CASE("str_rtl")
{
	x69::str str {u8"너는나를존중해야한다나는발롱도르5개와"};

	std::u32string stl;

	for (auto&& x : str | std::views::reverse)
	{
		stl.push_back(static_cast<char32_t>(x));
	}

	CHECK(stl == U"와개5르도롱발는나다한야해중존를나는너");
}

TEST_CASE("cat_ltr")
{
	auto cat {u8"미안하다이거보여주려고"_txt + u8"???"};

	std::u32string stl;

	for (auto&& x : cat /* forward-iterator */)
	{
		stl.push_back(static_cast<char32_t>(x));
	}

	CHECK(stl == U"미안하다이거보여주려고???"); // ㅈㅅㅋ
}

TEST_CASE("cat_rtl")
{
	auto cat {u8"미안하다이거보여주려고"_txt + u8"???"};

	std::u32string stl;

	for (auto&& x : cat | std::views::reverse)
	{
		stl.push_back(static_cast<char32_t>(x));
	}

	CHECK(stl == U"???고려주여보거이다하안미"); // ㅈㅅㅋ
}

TEST_CASE("unsafe")
{
	x69::str str {u8"슈퍼노바는 키스를 하기 전에"};

	using x69::use::N;

	CHECK(str == x69::txt {&str[0], &str[N]});
}

TEST_CASE("hash()")
{
	std::hash<x69::str8> hash1;
	std::hash<x69::txt8> hash2;

	CHECK(hash1(u8"ㅈㅅㅋ"_str) == hash2(u8"ㅈㅅㅋ"_txt));
	CHECK(hash1(u8"어쩔ㅋ"_str) != hash2(u8"저쩔ㅋ"_txt));
}

TEST_CASE("sanity")
{
	x69::str str {u8"abcabc"};

	// edge case handle; 0 search occurance
	CHECK(str.split(u8"ㅈㅅㅋ").size() == 1);
	CHECK(str.match(u8"ㅈㅅㅋ").size() == 0);

	CHECK(str.split(str.substr(0, 3)) == std::vector
	{             //     ↓
		u8""_txt, // |abc|abc|
		u8""_txt, // |abc|abc|
	});           //         ↑
	CHECK(str.match(str.substr(0, 3)) == std::vector
	{                // ↓~~~↓
		u8"abc"_txt, // |abc|abc|
		u8"abc"_txt, // |abc|abc|
	});              //     ↑~~~↑
}

TEST_CASE("poison")
{
	const auto fn = [](auto&& inˀ)
	{
		unsigned char raw [sizeof(x69::str8)];

		x69::str8 str {inˀ};
		x69::str8 tmp {inˀ};

		// copy test
		std::memset(raw, 0xFF, sizeof raw);

		auto* copy {std::construct_at(
		reinterpret_cast<x69::str8*>(raw),
		static_cast<x69::str8&>(str))};

		CHECK(str == *copy);
		std::destroy_at(copy);

		// move test
		std::memset(raw, 0xFF, sizeof raw);

		auto* move {std::construct_at(
		reinterpret_cast<x69::str8*>(raw),
		static_cast<x69::str8&&>(str))};

		CHECK(tmp == *move);
		std::destroy_at(move);
	};

	fn(u8"⣇⣿⠘⣿⣿⣿⡿⡿⣟⣟⢟⢟⢝⠵⡝⣿⡿⢂⣼⣿⣷⣌⠩⡫⡻⣝⠹⢿⣿⣷"
	   u8"⡆⣿⣆⠱⣝⡵⣝⢅⠙⣿⢕⢕⢕⢕⢝⣥⢒⠅⣿⣿⣿⡿⣳⣌⠪⡪⣡⢑⢝⣇"
	   u8"⡆⣿⣿⣦⠹⣳⣳⣕⢅⠈⢗⢕⢕⢕⢕⢕⢈⢆⠟⠋⠉⠁⠉⠉⠁⠈⠼⢐⢕⢽"
	   u8"⡗⢰⣶⣶⣦⣝⢝⢕⢕⠅⡆⢕⢕⢕⢕⢕⣴⠏⣠⡶⠛⡉⡉⡛⢶⣦⡀⠐⣕⢕"
	   u8"⡝⡄⢻⢟⣿⣿⣷⣕⣕⣅⣿⣔⣕⣵⣵⣿⣿⢠⣿⢠⣮⡈⣌⠨⠅⠹⣷⡀⢱⢕"
	   u8"⡝⡵⠟⠈⢀⣀⣀⡀⠉⢿⣿⣿⣿⣿⣿⣿⣿⣼⣿⢈⡋⠴⢿⡟⣡⡇⣿⡇⡀⢕"
	   u8"⡝⠁⣠⣾⠟⡉⡉⡉⠻⣦⣻⣿⣿⣿⣿⣿⣿⣿⣿⣧⠸⣿⣦⣥⣿⡇⡿⣰⢗⢄"
	   u8"⠁⢰⣿⡏⣴⣌⠈⣌⠡⠈⢻⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣬⣉⣉⣁⣄⢖⢕⢕⢕"
	   u8"⡀⢻⣿⡇⢙⠁⠴⢿⡟⣡⡆⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣷⣵⣵⣿"
	   u8"⡻⣄⣻⣿⣌⠘⢿⣷⣥⣿⠇⣿⣿⣿⣿⣿⣿⠛⠻⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿"
	   u8"⣷⢄⠻⣿⣟⠿⠦⠍⠉⣡⣾⣿⣿⣿⣿⣿⣿⢸⣿⣦⠙⣿⣿⣿⣿⣿⣿⣿⣿⠟"
	   u8"⡕⡑⣑⣈⣻⢗⢟⢞⢝⣻⣿⣿⣿⣿⣿⣿⣿⠸⣿⠿⠃⣿⣿⣿⣿⣿⣿⡿⠁⣠"
	   u8"⡝⡵⡈⢟⢕⢕⢕⢕⣵⣿⣿⣿⣿⣿⣿⣿⣿⣿⣶⣶⣿⣿⣿⣿⣿⠿⠋⣀⣈⠙"
	   u8"⡝⡵⡕⡀⠑⠳⠿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠿⠛⢉⡠⡲⡫⡪⡪⡣");
}

TEST_CASE("UTF-16")
{
	// UTF-16 PLANE 2; {0x10000 | ?} instead of {0x10000 + ?}
	x69::str str {u"\U00020000\U00020BB7\U0010FFFF\U0001D54F"};

	CHECK(str[0] == U'\U00020000');
	CHECK(str[1] == U'\U00020BB7');
	CHECK(str[2] == U'\U0010FFFF');
	CHECK(str[3] == U'\U0001D54F');

	CHECK(str == U"\U00020000\U00020BB7\U0010FFFF\U0001D54F");
}

TEST_CASE("fileof")
{
	const auto fn = [](std::string_view data)
	{
		std::ofstream {"./test/str/test.tmp", std::ios::binary}
		.write
		(data.data(), static_cast<std::streamsize>(data.size()));

		return *x69::fileof("./test/str/test.tmp"); // temporal
	};

	CHECK(std::get<x69::str8>(fn("a\r")) == u8"a\n");
	CHECK(std::get<x69::str8>(fn("a\rb")) == u8"a\nb");

	CHECK(std::get<x69::str8>(fn("a\r\nb")) == u8"a\nb");
	CHECK(std::get<x69::str8>(fn("a\r\rb")) == u8"a\n\nb");

	CHECK(std::get<x69::str8>(fn("\r\n\r\n")) == u8"\n\n");
	CHECK(std::get<x69::str8>(fn("a\r\r\nb")) == u8"a\n\nb");

	CHECK(std::get<x69::str16>(*x69::fileof("./test/str/utf16le.txt"))
	      ==
	      std::get<x69::str16>(*x69::fileof("./test/str/utf16be.txt")));
}

#endif //CLOSE_CONFIG_IMPLEMENT_WITH_MAIN
