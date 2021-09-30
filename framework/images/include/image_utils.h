/*
 * Copyright (C) 2021 Kaihongdigi Limited, 
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *   http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
*/

#ifndef AI_INTEGRATION_IMAGE_UTILS_H
#define AI_INTEGRATION_IMAGE_UTILS_H

#include <string>

class ImageUtils{
public:
    static unsigned char *Imread(const std::string& path, int& h, int& w, int& c);
    static void Imwrite(const std::string& path, unsigned char* data, int h, int w, int c);
    static void FreeImage(unsigned char*data);
};

#endif
