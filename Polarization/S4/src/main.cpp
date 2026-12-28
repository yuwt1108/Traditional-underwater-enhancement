#include "polarizedDehaze.h"
#include <filesystem>
#include <fstream>
#include <iostream>
namespace fs = std::filesystem;

cv::Mat readImage(const fs::path& path) {
    std::ifstream in(path, std::ios::binary);
    std::vector<uchar> buf((std::istreambuf_iterator<char>(in)), {});
    if (buf.empty()) throw std::runtime_error("Missing or empty image");
    auto im = cv::imdecode(buf, cv::IMREAD_COLOR);
    if (im.empty()) throw std::runtime_error("Cannot decode image");
    return im;
}
#ifdef _WIN32
int wmain(int argc, wchar_t** argv)
#else
int main(int argc, char** argv)
#endif
try {
    if (argc != 5 && argc != 6) {
        std::cerr << "shen I0 I60 I120 out.png\nshen I0 I45 I90 I135 out.png\n";
        return 2;
    }
    fs::path dest(argv[argc-1]);
    if (dest.extension() != ".png" || fs::exists(dest))
        throw std::runtime_error("Choose a new .png output path");
    cv::setNumThreads(2);
    auto a = readImage(argv[1]);
    const auto size = a.size();
    if (size.width % 2 || size.height % 2 || size.width < 64 || size.height < 64)
        throw std::runtime_error("Expected even dimensions >= 64");
    auto load = [&](int i) {
        auto im = readImage(argv[i]);
        if (im.size() != size) throw std::runtime_error("Input sizes differ");
        return im;
    };
    cv::Mat b, c;
    if (argc == 5) {
        b = load(2);
        c = load(3);
    } else {
        // Match the four-angle adapter used in the comparison experiment.
        cv::Mat x,y,z,w;
        a.convertTo(x,CV_32F);
        load(2).convertTo(y,CV_32F);
        load(3).convertTo(z,CV_32F);
        load(4).convertTo(w,CV_32F);
        cv::Mat mid=(x+y+z+w)*0.25-(x-z)*0.25, diff=(y-w)*0.433012701892;
        cv::Mat l=mid+diff, h=mid-diff;
        l.convertTo(b,CV_8U);
        h.convertTo(c,CV_8U);
    }
    PolarizedDehazing proc(a,b,c,0.5f);
    proc.polarizationDehazeImage();
    cv::Mat out;
    cv::resize(proc.OutPutJ(),out,size);
    std::vector<uchar> data;
    if (!cv::imencode(".png",out,data)) throw std::runtime_error("PNG encoding failed");
    std::ofstream file(dest, std::ios::binary);
    file.write(reinterpret_cast<const char*>(data.data()),data.size());
    file.close();
    if (!file) throw std::runtime_error("Cannot write PNG");
    return 0;
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
