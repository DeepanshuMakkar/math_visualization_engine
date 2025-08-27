#include "types/cam_types.h"

class Camera {
public:
    Camera(const cameraIntrinsics& intrinsics,
           const cameraExtrinsics& extrinsics)
        : mwidth(intrinsics.image_width),
          mheight(intrinsics.image_height),
          mfx(intrinsics.focal_length_x),
          mfy(intrinsics.flocal_length_y),
          mcx(intrinsics.principle_axis_x),
          mcy(intrinsics.principle_axis_y),

          mk1(intrinsics.distortion_coeff_k1),
          mk2(intrinsics.distortion_coeff_k2),
          mk3(intrinsics.distortion_coeff_k3),
          mk4(intrinsics.distortion_coeff_k4),
          mk5(intrinsics.distortion_coeff_k5),
          mk6(intrinsics.distortion_coeff_k6),

          mpos_x(extrinsics.pos_x),
          mpos_y(extrinsics.pos_y),
          mpos_z(extrinsics.pos_z),
          myaw(extrinsics.rot_yaw),
          mpitch(extrinsics.rot_pitch),
          mroll(extrinsics.rot_roll)
    {
        
    }

    void convertWorldtoCamRay()
    {


    }

private:
    unsigned int mwidth, mheight;
    float mfx, mfy, mcx, mcy;
    float mpos_x, mpos_y, mpos_z;
    float myaw, mpitch, mroll;
    float mk1, mk2, mk3, mk4, mk5, mk6;
};

