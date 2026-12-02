/* SPDX-License-Identifier: BSD-3-Clause */

/* Copyright (c) 2026, Sheng. */

#include <string.h>
#include <zlib.h>

#include <uk/test.h>

static const unsigned char zlib_test_input[] = "Unikraft zlib test";

UK_TESTCASE(zlib, memory_roundtrip)
{
	unsigned char compressed[128], restored[128];
	uLongf compressed_len = sizeof(compressed);
	uLongf restored_len = sizeof(restored);
	int ret;

	UK_TEST_EXPECT(!strcmp(zlibVersion(), ZLIB_VERSION));
	ret = compress2(compressed, &compressed_len, zlib_test_input,
			sizeof(zlib_test_input), 6);
	UK_TEST_EXPECT_SNUM_EQ(ret, Z_OK);
	if (ret != Z_OK)
		return;
	ret = uncompress(restored, &restored_len, compressed, compressed_len);
	UK_TEST_EXPECT_SNUM_EQ(ret, Z_OK);
	if (ret == Z_OK) {
		UK_TEST_EXPECT_SNUM_EQ(restored_len, sizeof(zlib_test_input));
		if (restored_len == sizeof(zlib_test_input))
			UK_TEST_EXPECT(!memcmp(zlib_test_input, restored,
					       restored_len));
	}
}

UK_TESTCASE(zlib, gzip_stream_roundtrip)
{
	unsigned char compressed[128], restored[128];
	z_stream encoder = {0};
	z_stream decoder = {0};
	uInt compressed_len;
	int ret;

	ret = deflateInit2(&encoder, 6, Z_DEFLATED, 31, 8,
			   Z_DEFAULT_STRATEGY);
	UK_TEST_EXPECT_SNUM_EQ(ret, Z_OK);
	if (ret != Z_OK)
		return;
	encoder.next_in = (Bytef *)zlib_test_input;
	encoder.avail_in = sizeof(zlib_test_input);
	encoder.next_out = compressed;
	encoder.avail_out = sizeof(compressed);
	ret = deflate(&encoder, Z_FINISH);
	UK_TEST_EXPECT_SNUM_EQ(ret, Z_STREAM_END);
	compressed_len = encoder.total_out;
	UK_TEST_EXPECT_SNUM_EQ(deflateEnd(&encoder), Z_OK);
	if (ret != Z_STREAM_END)
		return;

	ret = inflateInit2(&decoder, 31);
	UK_TEST_EXPECT_SNUM_EQ(ret, Z_OK);
	if (ret != Z_OK)
		return;
	decoder.next_in = compressed;
	decoder.avail_in = compressed_len;
	decoder.next_out = restored;
	decoder.avail_out = sizeof(restored);
	ret = inflate(&decoder, Z_FINISH);
	UK_TEST_EXPECT_SNUM_EQ(ret, Z_STREAM_END);
	if (ret == Z_STREAM_END) {
		UK_TEST_EXPECT_SNUM_EQ(decoder.total_out,
				       sizeof(zlib_test_input));
		if (decoder.total_out == sizeof(zlib_test_input))
			UK_TEST_EXPECT(!memcmp(zlib_test_input, restored,
					       sizeof(zlib_test_input)));
	}
	UK_TEST_EXPECT_SNUM_EQ(inflateEnd(&decoder), Z_OK);
}

UK_TESTCASE(zlib, checksum)
{
	UK_TEST_EXPECT_SNUM_EQ(crc32(0, (const Bytef *)"123456789", 9),
			       0xcbf43926UL);
}

uk_testsuite_register(zlib, NULL);
