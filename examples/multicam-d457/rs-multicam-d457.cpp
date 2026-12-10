// License: Apache 2.0. See LICENSE file in root directory.
// Copyright(c) 2015-2017 RealSense, Inc. All Rights Reserved.

// rs-multicam with explicit stream profiles for MIPI/GMSL D457 modules.
// The depth and colour streams of a GMSL D457 share serializer and
// deserializer pads; once one of them streams, the kernel refuses format
// changes on the other. The SDK default profiles differ from the formats the
// pads carry, so request the module's native depth and colour profiles.

#include <librealsense2/rs.hpp>
#include "example.hpp"

#include <cstdlib>
#include <map>
#include <string>
#include <vector>

int main(int argc, char * argv[]) try
{
    int depth_width = 1280, depth_height = 720;
    int color_width = 1280, color_height = 800;
    int fps = 30;
    if (argc == 6)
    {
        depth_width = std::atoi(argv[1]);
        depth_height = std::atoi(argv[2]);
        color_width = std::atoi(argv[3]);
        color_height = std::atoi(argv[4]);
        fps = std::atoi(argv[5]);
    }
    else if (argc != 1)
    {
        std::cerr << "Usage: " << argv[0] << " [depth_w depth_h color_w color_h fps]\n";
        return EXIT_FAILURE;
    }

    window app(1280, 960, "CPP Multi-Camera Example (D457 MIPI profiles)");

    rs2::context                          ctx;
    std::map<std::string, rs2::colorizer> colorizers;
    std::vector<rs2::pipeline>            pipelines;

    std::vector<std::string>              serials;
    for (auto&& dev : ctx.query_devices())
        serials.push_back(dev.get_info(RS2_CAMERA_INFO_SERIAL_NUMBER));

    for (auto&& serial : serials)
    {
        rs2::pipeline pipe(ctx);
        rs2::config cfg;
        cfg.enable_device(serial);
        cfg.enable_stream(RS2_STREAM_DEPTH, depth_width, depth_height, RS2_FORMAT_Z16, fps);
        cfg.enable_stream(RS2_STREAM_COLOR, color_width, color_height, RS2_FORMAT_RGB8, fps);
        pipe.start(cfg);
        pipelines.emplace_back(pipe);
        colorizers[serial] = rs2::colorizer();
    }

    std::map<int, rs2::frame> render_frames;

    while (app)
    {
        std::vector<rs2::frame> new_frames;
        for (auto &&pipe : pipelines)
        {
            rs2::frameset fs;
            if (pipe.poll_for_frames(&fs))
            {
                for (const rs2::frame& f : fs)
                    new_frames.emplace_back(f);
            }
        }

        for (const auto& frame : new_frames)
        {
            auto serial = rs2::sensor_from_frame(frame)->get_info(RS2_CAMERA_INFO_SERIAL_NUMBER);
            render_frames[frame.get_profile().unique_id()] = colorizers[serial].process(frame);
        }

        app.show(render_frames);
    }

    return EXIT_SUCCESS;
}
catch (const rs2::error & e)
{
    std::cerr << "RealSense error calling " << e.get_failed_function() << "(" << e.get_failed_args() << "):\n    " << e.what() << std::endl;
    return EXIT_FAILURE;
}
catch (const std::exception & e)
{
    std::cerr << e.what() << std::endl;
    return EXIT_FAILURE;
}
