#include <iostream>
#include <libcamera/libcamera.h>

int main()
{
    // 1. 카메라 관리자 객체 생성
    libcamera::CameraManager manager;

    // 2. 카메라 관리자 시작
    // start(): 성공 시 0, 실패 시 음수 반환
    if (manager.start() != 0) {
        std::cerr << "카메라 관리자 시작 실패" << std::endl;
        return 1;
    }

    // 3. 연결된 카메라 목록 가져오기
    // auto: 컴파일러가 반환값을 기반으로 자료형을 추론
    // cameras: vector<shared_ptr<Camera>>
    auto cameras = manager.cameras();

    // 4. 연결된 카메라 개수 출력
    auto size = cameras.size();

    std::cout << "카메라 개수: " << size << std::endl;

    // 5. 각 카메라 ID 출력
    for (std::size_t i = 0; i < size; i++) {
        std::cout << i << "번째: "
                  << cameras[i]->id() << std::endl;
    }

    // 6. 카메라 존재 여부 확인
    // 카메라가 없으면 프로그램 조기 종료 (Early Return)
    if (cameras.empty()) {
        std::cerr << "연결된 카메라가 없습니다." << std::endl;

        manager.stop();
        return 1;
    }

    // 7. 첫 번째 카메라 선택
    // Camera 객체가 아닌 shared_ptr를 복사
    auto camera_0 = cameras[0];

    // 8. 카메라 독점 사용권 획득
    if (camera_0->acquire() != 0) {
        std::cerr << "카메라 사용권 획득 실패" << std::endl;

        camera_0.reset();
        cameras.clear();
        manager.stop();

        return 1;
    }

    std::cout << "카메라 사용권 획득 성공" << std::endl;

    // 9. 기본 카메라 설정 객체 생성
    // VideoRecording: 연속적인 영상 수집 목적
    // config: unique_ptr<CameraConfiguration>
    auto config = camera_0->generateConfiguration(
        {libcamera::StreamRole::VideoRecording}
    );

    // 10. 설정 객체 생성 성공 여부 확인
    // !config: 스마트 포인터가 nullptr인지 확인
    // empty(): 스트림 설정이 존재하는지 확인
    if (!config || config->empty()) {
        std::cerr << "카메라 설정 생성 실패" << std::endl;

        config.reset();
        camera_0->release();
        camera_0.reset();
        cameras.clear();
        manager.stop();

        return 1;
    }

    std::cout << "카메라 설정 생성 성공" << std::endl;

    // 11. 첫 번째 스트림 설정에 접근
    // auto&: 객체를 복사하지 않고 원본에 참조
    auto& streamConfig = config->at(0);

    // 12. 기본 카메라 설정 정보 출력
    std::cout << "\n===== Camera Configuration ====="
              << std::endl;

    std::cout << "Resolution: "
              << streamConfig.size.width << " x "
              << streamConfig.size.height << std::endl;

    std::cout << "Pixel Format: "
              << streamConfig.pixelFormat.toString()
              << std::endl;

    std::cout << "Buffer Count: "
              << streamConfig.bufferCount << std::endl;

    std::cout << "================================\n"
              << std::endl;

    // 13. 카메라 설정 객체 해제
    // 이후 streamConfig 참조자에 접근하면 안 됨
    config.reset();

    // 14. 카메라 독점 사용권 반환
    camera_0->release();

    // 15. 개별 스마트 포인터 참조 해제
    camera_0.reset();

    // 16. vector 내부의 모든 스마트 포인터 참조 해제
    // CameraManager 종료 전 카메라 참조를 해제
    cameras.clear();

    // 17. 카메라 관리자 종료
    manager.stop();

    std::cout << "프로그램 정상 종료" << std::endl;

    return 0;
}